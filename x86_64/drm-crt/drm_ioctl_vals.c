#include <stdio.h>
#include <drm/drm_mode.h>

int main(void) {
printf("DRM_IOCTL_MODE_CREATE_DUMB = 0x%08lx\n", (unsigned long)DRM_IOCTL_MODE_CREATE_DUMB);
printf("DRM_IOCTL_MODE_MAP_DUMB    = 0x%08lx\n", (unsigned long)DRM_IOCTL_MODE_MAP_DUMB);
printf("DRM_IOCTL_MODE_DESTROY_DUMB= 0x%08lx\n", (unsigned long)DRM_IOCTL_MODE_DESTROY_DUMB);
printf("DRM_IOCTL_MODE_ADDFB2      = 0x%08lx\n", (unsigned long)DRM_IOCTL_MODE_ADDFB2);
printf("DRM_IOCTL_MODE_SETCRTC     = 0x%08lx\n", (unsigned long)DRM_IOCTL_MODE_SETCRTC);
return 0;
}
