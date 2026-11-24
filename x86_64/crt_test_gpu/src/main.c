#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <sys/mman.h>
#include <xf86drm.h>
#include <xf86drmMode.h>

// Struttura per mantenere lo stato del target AMD
struct amd_display_target {
    int fd;
    drmModeConnector *connector;
    drmModeEncoder *encoder;
    drmModeCrtc *crtc;
    drmModeModeInfo mode;
    uint32_t fb_id;
    uint32_t handle;
    uint32_t size;
    uint32_t pitch;
    uint8_t *map_ptr;
};

int main(int argc, char **argv) {
    struct amd_display_target target = {0};
    drmModeRes *resources;
    
    // 1. Apertura del device nodo AMD. 
    // Su configurazioni dual-GPU MacBook Pro, card1 è solitamente la Radeon dedicata.
    const char *device_path = "/dev/dri/card1"; 
    target.fd = open(device_path, O_RDWR | O_CLOEXEC);
    if (target.fd < 0) {
        fprintf(stderr, "ERRORE: Impossibile aprire %s. Verifica i permessi o il numero della card.\n", device_path);
        return -1;
    }

    // 2. Recupero delle risorse DRM
    resources = drmModeGetResources(target.fd);
    if (!resources) {
        fprintf(stderr, "ERRORE: drmModeGetResources fallito.\n");
        close(target.fd);
        return -1;
    }

    // 3. Ricerca del connettore attivo (il CRT su DP-5)
    for (int i = 0; i < resources->count_connectors; i++) {
        drmModeConnector *conn = drmModeGetConnector(target.fd, resources->connectors[i]);
        if (conn && conn->connection == DRM_MODE_CONNECTED && conn->count_modes > 0) {
            target.connector = conn;
            // Selezioniamo la modalità preferita (solitamente la prima)
            target.mode = conn->modes[0];
            printf("Connettore trovato: ID %d, Risoluzione Target: %dx%d\n", 
                   conn->connector_id, target.mode.hdisplay, target.mode.vdisplay);
            break;
        }
        drmModeFreeConnector(conn);
    }

    if (!target.connector) {
        fprintf(stderr, "ERRORE: Nessun monitor CRT connesso/attivo trovato.\n");
        goto cleanup;
    }

    // 4. Ricerca di un Encoder e CRTC validi
    target.encoder = drmModeGetEncoder(target.fd, target.connector->encoder_id);
    if (!target.encoder) {
        fprintf(stderr, "ERRORE: Impossibile recuperare l'encoder.\n");
        goto cleanup;
    }
    
    // Salviamo lo stato del CRTC originale per un eventuale ripristino pulito
    drmModeCrtc *saved_crtc = drmModeGetCrtc(target.fd, target.encoder->crtc_id);
    target.crtc = drmModeGetCrtc(target.fd, target.encoder->crtc_id);

    // 5. Creazione del Dumb Buffer
    struct drm_mode_create_dumb create_dumb = {0};
    create_dumb.width = target.mode.hdisplay;
    create_dumb.height = target.mode.vdisplay;
    create_dumb.bpp = 32;

    if (drmIoctl(target.fd, DRM_IOCTL_MODE_CREATE_DUMB, &create_dumb) < 0) {
        fprintf(stderr, "ERRORE: Creazione Dumb Buffer fallita.\n");
        goto cleanup;
    }

    target.handle = create_dumb.handle;
    target.pitch = create_dumb.pitch;
    target.size = create_dumb.size;

    // 6. Registrazione del Framebuffer
    if (drmModeAddFB(target.fd, target.mode.hdisplay, target.mode.vdisplay, 
                     24, 32, target.pitch, target.handle, &target.fb_id) != 0) {
        fprintf(stderr, "ERRORE: drmModeAddFB fallito.\n");
        goto cleanup;
    }

    // 7. Mapping del Buffer in memoria utente (Ponte per la GPU Intel)
    struct drm_mode_map_dumb map_dumb = {0};
    map_dumb.handle = target.handle;
    
    if (drmIoctl(target.fd, DRM_IOCTL_MODE_MAP_DUMB, &map_dumb) < 0) {
        fprintf(stderr, "ERRORE: DRM_IOCTL_MODE_MAP_DUMB fallito.\n");
        goto cleanup;
    }

    target.map_ptr = mmap(0, target.size, PROT_READ | PROT_WRITE, 
                          MAP_SHARED, target.fd, map_dumb.offset);
    if (target.map_ptr == MAP_FAILED) {
        fprintf(stderr, "ERRORE: mmap fallito.\n");
        goto cleanup;
    }

    printf("Buffer allocato e mappato all'indirizzo: %p (Dimensione: %u bytes)\n", 
           (void*)target.map_ptr, target.size);

    // Coloriamo lo schermo di grigio per testare l'output analogico
    memset(target.map_ptr, 0x55, target.size);

    // 8. Esecuzione del Modeset (Accensione fisica dei pixel sul CRT)
    if (drmModeSetCrtc(target.fd, target.crtc->crtc_id, target.fb_id, 0, 0, 
                       &target.connector->connector_id, 1, &target.mode) != 0) {
        fprintf(stderr, "ERRORE: drmModeSetCrtc fallito.\n");
        goto cleanup;
    }

    printf("KMS Inizializzato. Schermo in esecuzione. Premi INVIO per terminare il job...\n");
    getchar(); // Attesa bloccante

    // 9. Ripristino e Pulizia
    if (saved_crtc) {
        drmModeSetCrtc(target.fd, saved_crtc->crtc_id, saved_crtc->buffer_id, 
                       saved_crtc->x, saved_crtc->y, 
                       &target.connector->connector_id, 1, &saved_crtc->mode);
        drmModeFreeCrtc(saved_crtc);
    }

cleanup:
    if (target.map_ptr && target.map_ptr != MAP_FAILED) munmap(target.map_ptr, target.size);
    if (target.fb_id) drmModeRmFB(target.fd, target.fb_id);
    if (target.handle) {
        struct drm_mode_destroy_dumb destroy_dumb = { .handle = target.handle };
        drmIoctl(target.fd, DRM_IOCTL_MODE_DESTROY_DUMB, &destroy_dumb);
    }
    if (target.crtc) drmModeFreeCrtc(target.crtc);
    if (target.encoder) drmModeFreeEncoder(target.encoder);
    if (target.connector) drmModeFreeConnector(target.connector);
    if (resources) drmModeFreeResources(resources);
    if (target.fd >= 0) close(target.fd);

    return 0;
}
