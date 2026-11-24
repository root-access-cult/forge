#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>
#include <errno.h>
#include <sys/mman.h>
#include <xf86drm.h>
#include <xf86drmMode.h>
#include <drm_fourcc.h>

#define W 720
#define H 576

int main(void){
    const char *card = getenv("BAS2C_CARD");
    if(!card) card = "/dev/dri/card0";
    int fd = open(card, O_RDWR | O_CLOEXEC);
    if(fd < 0){ fprintf(stderr,"open %s: %s\n", card, strerror(errno)); return 1; }

    drmModeRes *res = drmModeGetResources(fd);
    if(!res){ fprintf(stderr,"GetResources: %s\n", strerror(errno)); return 1; }

    /* --- trova connettore connesso --- */
    uint32_t conn_id = 0;
    drmModeConnector *conn = NULL;
    const char *env_conn = getenv("BAS2C_CONN_ID");
    if(env_conn){
        conn_id = (uint32_t)strtoul(env_conn,0,0);
        conn = drmModeGetConnector(fd, conn_id);
    }
    if(!conn){
        conn_id = 0;
        for(int i=0;i<res->count_connectors;i++){
            drmModeConnector *c = drmModeGetConnector(fd, res->connectors[i]);
            if(!c) continue;
            if(c->connection == DRM_MODE_CONNECTED){
                conn = c; conn_id = c->connector_id; break;
            }
            drmModeFreeConnector(c);
        }
    }
    if(!conn){ fprintf(stderr,"nessun connettore connesso\n"); return 1; }
    printf("connector: %u\n", conn_id);

    /* --- scegli CRTC --- */
    uint32_t crtc_id = 0;
    const char *env_crtc = getenv("BAS2C_CRTC_ID");
    if(env_crtc) crtc_id = (uint32_t)strtoul(env_crtc,0,0);
    if(!crtc_id && conn->encoder_id){
        drmModeEncoder *enc = drmModeGetEncoder(fd, conn->encoder_id);
        if(enc){ crtc_id = enc->crtc_id; drmModeFreeEncoder(enc); }
    }
    if(!crtc_id && res->count_crtcs) crtc_id = res->crtcs[0];
    if(!crtc_id){ fprintf(stderr,"nessun CRTC\n"); return 1; }
    printf("crtc: %u\n", crtc_id);

    /* --- dumb buffer 32bpp --- */
    struct drm_mode_create_dumb creq = {0};
    creq.width = W; creq.height = H; creq.bpp = 32;
    if(drmIoctl(fd, DRM_IOCTL_MODE_CREATE_DUMB, &creq) < 0){
        fprintf(stderr,"CREATE_DUMB: %s\n", strerror(errno)); return 1; }
    printf("pitch=%u size=%llu\n", creq.pitch, (unsigned long long)creq.size);

    struct drm_mode_fb_cmd2 fb = {0};
    fb.width = W; fb.height = H;
    fb.pixel_format = DRM_FORMAT_XRGB8888;
    fb.handles[0] = creq.handle;
    fb.pitches[0] = creq.pitch;
    if(drmIoctl(fd, DRM_IOCTL_MODE_ADDFB2, &fb) < 0){
        fprintf(stderr,"ADDFB2: %s\n", strerror(errno)); return 1; }

    struct drm_mode_map_dumb mreq = {0};
    mreq.handle = creq.handle;
    if(drmIoctl(fd, DRM_IOCTL_MODE_MAP_DUMB, &mreq) < 0){
        fprintf(stderr,"MAP_DUMB: %s\n", strerror(errno)); return 1; }

    uint32_t *map = mmap(0, creq.size, PROT_READ|PROT_WRITE, MAP_SHARED, fd, mreq.offset);
    if(map == MAP_FAILED){ fprintf(stderr,"mmap: %s\n", strerror(errno)); return 1; }

    memset(map, 0, creq.size);

    /* --- 4 quadranti --- */
    uint32_t stride32 = creq.pitch / 4;
    for(int y=0;y<H;y++) for(int x=0;x<W;x++){
        uint32_t col = (y < H/2)
            ? ((x < W/2) ? 0x00FF0000 : 0x0000FF00)
            : ((x < W/2) ? 0x000000FF : 0x00FFFFFF);
        map[y*stride32 + x] = col;
    }

    /* --- modo PAL 720x576@50 --- */
    struct drm_mode_modeinfo mode = {0};
    mode.clock = 27000;
    mode.hdisplay = 720; mode.hsync_start = 732; mode.hsync_end = 796; mode.htotal = 864;
    mode.vdisplay = 576; mode.vsync_start = 581; mode.vsync_end = 586; mode.vtotal = 625;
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
    if(drmIoctl(fd, DRM_IOCTL_MODE_SETCRTC, &setcrtc) < 0){
        fprintf(stderr,"SETCRTC: %s (errno=%d)\n", strerror(errno), errno); return 1; }
    printf("SETCRTC ok, fb_id=%u\n", fb.fb_id);

    printf("pattern sul CRT. Invio per uscire...\n");
    getchar();

    munmap(map, creq.size);
    close(fd);
    return 0;
}
