#include "title_lookup.h"
#include <sqlite3.h>
#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include <ctype.h>

static int date_valid(const char *d) {
    if (!d || strlen(d)!=10 || d[4]!='-' || d[7]!='-') return 0;
    for (int i=0;i<10;i++) if (i!=4 && i!=7 && !isdigit((unsigned char)d[i])) return 0;
    int y=0,m=0,day=0;
    if (sscanf(d,"%4d-%2d-%2d",&y,&m,&day)!=3 || y<1800 || y>2200 || m<1 || m>12) return 0;
    int days[]={0,31,28,31,30,31,30,31,31,30,31,30,31};
    if (m==2 && (y%4==0 && (y%100!=0 || y%400==0))) days[2]=29;
    return day>=1 && day<=days[m];
}
static int copy_text(char *out,size_t cap,const unsigned char *text) {
    if (!text) return 0;
    size_t n=strlen((const char *)text);
    if (n>=cap) return 0;
    memcpy(out,text,n+1);return 1;
}
int swf_title_lookup(const char *database,const char *title_code,
                     const char *date,swf_title_result *result) {
    if (!database || !title_code || !result || !date_valid(date)) return -1;
    if (!*database || !*title_code || strlen(title_code)>100) return -1;
    sqlite3 *db=NULL;sqlite3_stmt *st=NULL;
    swf_title_result out={0};
    out.partial_coverage=1;
    int rc=sqlite3_open_v2(database,&db,SQLITE_OPEN_READONLY|SQLITE_OPEN_NOMUTEX,NULL);
    if (rc!=SQLITE_OK) goto fail;
    rc=sqlite3_prepare_v2(db,"SELECT url FROM title WHERE id=?1",-1,&st,NULL);
    if (rc!=SQLITE_OK || sqlite3_bind_text(st,1,title_code,-1,SQLITE_TRANSIENT)!=SQLITE_OK)goto fail;
    if (sqlite3_step(st)!=SQLITE_ROW || !copy_text(out.source_url,sizeof out.source_url,sqlite3_column_text(st,0)))goto fail;
    sqlite3_finalize(st);st=NULL;
    rc=sqlite3_prepare_v2(db,"SELECT holder FROM reign WHERE title_id=?1 AND start<=?2 AND end>=?2 ORDER BY start,holder",-1,&st,NULL);
    if (rc!=SQLITE_OK || sqlite3_bind_text(st,1,title_code,-1,SQLITE_TRANSIENT)!=SQLITE_OK ||
        sqlite3_bind_text(st,2,date,-1,SQLITE_TRANSIENT)!=SQLITE_OK)goto fail;
    while ((rc=sqlite3_step(st))==SQLITE_ROW) {
        if (out.candidate_count < 2 &&
            !copy_text(out.holder[out.candidate_count],sizeof out.holder[0],sqlite3_column_text(st,0)))goto fail;
        if (out.candidate_count<10000u)out.candidate_count++;
    }
    if (rc!=SQLITE_DONE)goto fail;
    out.status=out.candidate_count==0?SWF_TITLE_UNKNOWN:
        out.candidate_count==1?SWF_TITLE_HOLDER:SWF_TITLE_TRANSITION;
    *result=out;
    sqlite3_finalize(st);sqlite3_close(db);
    return 0;
fail:
    if (st)sqlite3_finalize(st);
    if (db)sqlite3_close(db);
    return -1; /* never overwrite caller on error */
}
