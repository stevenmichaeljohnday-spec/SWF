#ifndef WF1989_FACTORY_IMPORT_H
#define WF1989_FACTORY_IMPORT_H
#include "../../create-a-pro/franchise/franchise.h"
/* Add the eight authenticated 1989 candidate identities to an existing CAP0
 * franchise catalogue. Gameplay and asset certification remain deliberately
 * FALSE. Preflight duplicate and capacity checks avoid partial inserts. */
swf_status wf1989_register_candidates(swf_catalog *catalog);
#endif
