#include <stddef.h>
#include <stdio.h>
#include <drm/drm_mode.h>

int main(void) {
printf("sizeof(struct drm_mode_modeinfo) = %zu\n", sizeof(struct drm_mode_modeinfo));
printf("  clock=%zu hdisplay=%zu hsync_start=%zu hsync_end=%zu htotal=%zu hskew=%zu\n",
       offsetof(struct drm_mode_modeinfo, clock),
       offsetof(struct drm_mode_modeinfo, hdisplay),
       offsetof(struct drm_mode_modeinfo, hsync_start),
       offsetof(struct drm_mode_modeinfo, hsync_end),
       offsetof(struct drm_mode_modeinfo, htotal),
       offsetof(struct drm_mode_modeinfo, hskew));
printf("  vdisplay=%zu vsync_start=%zu vsync_end=%zu vtotal=%zu vscan=%zu vrefresh=%zu\n",
       offsetof(struct drm_mode_modeinfo, vdisplay),
       offsetof(struct drm_mode_modeinfo, vsync_start),
       offsetof(struct drm_mode_modeinfo, vsync_end),
       offsetof(struct drm_mode_modeinfo, vtotal),
       offsetof(struct drm_mode_modeinfo, vscan),
       offsetof(struct drm_mode_modeinfo, vrefresh));
printf("  flags=%zu type=%zu name=%zu\n",
       offsetof(struct drm_mode_modeinfo, flags),
       offsetof(struct drm_mode_modeinfo, type),
       offsetof(struct drm_mode_modeinfo, name));
printf("DRM_MODE_FLAG_NHSYNC=0x%x DRM_MODE_FLAG_NVSYNC=0x%x\n",
       DRM_MODE_FLAG_NHSYNC, DRM_MODE_FLAG_NVSYNC);
return 0;
}
