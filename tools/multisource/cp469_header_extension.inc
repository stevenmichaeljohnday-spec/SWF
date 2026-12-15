/* Optional CP469 source-stature compositor. Uses the existing CP444 PNG
 * decoding/alpha cache; coordinates already converted to 41% artwork space. */
typedef struct {
 wf_sc_draw_request pose;
 uint32_t ratio_num,ratio_den; /* CP468 target standing / measured 41% standing */
} wf_sc_scaled_request;
int wf_sc_scaled_probe(const wf_sa_library *library,const char *frame_root,
 const wf_sc_scaled_request *req,unsigned canvas_w,unsigned canvas_h);
int wf_sc_scaled_draw(const wf_sa_library *library,const char *frame_root,
 const wf_sc_scaled_request *req,uint32_t *framebuffer,unsigned width,
 unsigned height,unsigned stride_pixels,wf_sc_draw_result *out);
