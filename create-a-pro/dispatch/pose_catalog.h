#ifndef SWF_CP407_POSE_CATALOG_H
#define SWF_CP407_POSE_CATALOG_H
#include <stddef.h>
#include <stdint.h>
typedef struct {
    uint16_t donor_id, width, height;
    uint32_t source_bytes;
    const char *filename;
} swf_pose_asset;
size_t swf_pose_asset_count(void);
const swf_pose_asset *swf_pose_asset_by_id(unsigned donor_id);
#endif
