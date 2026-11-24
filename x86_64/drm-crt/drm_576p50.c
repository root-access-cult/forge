#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <drm/drm_fourcc.h>
#include <drm/drm_mode.h>

int main(void) {
    const uint32_t W = 720, H = 576;
    const uint32_t crtc_id = 67;
    const uint32_t conn_id = 97;

    int fd = open("/dev/dri/card0", O_RDWR | O_CLOEXEC);
    if (fd < 0) { perror("open"); return 1; }

    struct drm_mode_create_dumb creq = {0};
    creq.width = W;
    creq.height = H;
    creq.bpp = 32;
    if (ioctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &creq) < 0) {
        perror("CREATE_DUMB"); close(fd); return 1;
    }

    struct drm_mode_fb_cmd2 fb = {0};
    fb.width = W;
    fb.height = H;
    fb.pixel_format = DRM_FORMAT_XRGB8888;
    fb.handles[0] = creq.handle;
    fb.pitches[0] = creq.pitch;
    if (ioctl(fd, DRM_IOCTL_MODE_ADDFB2, &fb) < 0) {
        perror("ADDFB2"); close(fd); return 1;
    }

    struct drm_mode_map_dumb mreq = {0};
    mreq.handle = creq.handle;
    if (ioctl(fd, DRM_IOCTL_MODE_MAP_DUMB, &mreq) < 0) {
        perror("MAP_DUMB"); close(fd); return 1;
    }

    uint8_t *map = mmap(0, creq.size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, mreq.offset);
    if (map == MAP_FAILED) { perror("mmap"); close(fd); return 1; }

    uint32_t *px32 = (uint32_t *)map;
    uint32_t stride32 = pitch / sizeof(uint32_t);
    uint32_t vis_w = fb_w < 720 ? fb_w : 720;
    uint32_t vis_h = fb_h < 576 ? fb_h : 576;

    uint32_t cell = 48;          /* 8x8 -> 384x384 px */
    uint32_t board = cell * 8;
    uint32_t x0 = (vis_w > board) ? (vis_w - board) / 2 : 0;
    uint32_t y0 = (vis_h > board) ? (vis_h - board) / 2 : 0;

    for (uint32_t y = 0; y < vis_h; y++) {
        for (uint32_t x = 0; x < vis_w; x++) {
            uint32_t color = 0x00000000; /* nero */
            /* bordo sottile sull'area visibile 720x576 per verificare overscan/crop */
            if (x == 0 || y == 0 || x == vis_w - 1 || y == vis_h - 1) {
                color = 0x00404040;
            } else if (x >= x0 && x < x0 + board && y >= y0 && y < y0 + board) {
                uint32_t cx = (x - x0) / cell;
                uint32_t cy = (y - y0) / cell;
                color = ((cx + cy) % 2 == 0) ? 0x00FFFFFF : 0x00101010;
            }
            px32[y * stride32 + x] = color;
        }
    }

    /* Pattern a scacchiera/barre semplici in XRGB8888 */
    for (uint32_t y = 0; y < H; y++) {
        uint32_t *row = (uint32_t *)(map + y * creq.pitch);
        for (uint32_t x = 0; x < W; x++) {
            row[x] = ((x / 40 + y / 40) & 1) ? 0x00ffffff : 0x00102040;
        }
    }

    struct drm_mode_modeinfo mode = {0};
    mode.clock = 27000;
    mode.hdisplay = 720;
    mode.hsync_start = 732;
    mode.hsync_end = 796;
    mode.htotal = 864;
    mode.vdisplay = 576;
    mode.vsync_start = 581;
    mode.vsync_end = 586;
    mode.vtotal = 625;
    mode.vrefresh = 50;
    mode.flags = DRM_MODE_FLAG_NHSYNC | DRM_MODE_FLAG_NVSYNC;
    mode.type = DRM_MODE_TYPE_USERDEF;
    snprintf(mode.name, DRM_DISPLAY_MODE_LEN, "720x576");

    struct drm_mode_crtc setcrtc = {0};
    setcrtc.set_connectors_ptr = (uint64_t)(uintptr_t)&conn_id;
    setcrtc.count_connectors = 1;
    setcrtc.crtc_id = crtc_id;
    setcrtc.fb_id = fb.fb_id;
    setcrtc.mode_valid = 1;
    setcrtc.mode = mode;

    if (ioctl(fd, DRM_IOCTL_MODE_SETCRTC, &setcrtc) < 0) {
        fprintf(stderr, "SETCRTC failed: %s (errno=%d)\n", strerror(errno), errno);
    } else {
        printf("SETCRTC ok (fb_id=%u), premi Invio per uscire...\n", fb.fb_id);
        getchar();
    }

    munmap(map, creq.size);
    close(fd);
    return 0;
}
