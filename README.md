# forge
build, containerizzazione e deployment POSIX compliant

Framework CLI modulare scritto in **POSIX `sh`** per la gestione del ciclo di vita di progetti multi-target e multi-architettura: creazione da template, adozione di directory esistenti, compilazione isolata in container **Podman**, integrazione con editor/LSP e deployment verso ambienti locali, remoti, virtualizzati (`QEMU`) e hardware/embedded.

---

## Caratteristiche principali

* **Compatibilità POSIX `sh`:** script progettati per girare in shell POSIX rigorose (`sh` / `dash`), con validazione esplicita di percorsi, nomi di progetto, architetture e destinazioni prima di eseguire operazioni su file system, container o reti.
* **Compilazione containerizzata con Podman:** isolamento delle toolchain tramite immagini per progetto/architettura (`pd_build_env`, `pd_compile`), supporto a build **CMake** (con generazione di `compile_commands.json`) e build basate su script shell (`src/build.sh` -> `out/` -> `artifacts/`).
* **Supporto multi-target e multi-architettura:** gestione di ambienti `x86_64`, `arm32`, `arm64`, `riscv64`, schede single-board (`pizero2w`), microcontrollori e cluster (`pico_rp2040`, `pico_rp2350`, `pico_cluster`), emulazione `QEMU` e display/CRT.
* **Deployment estensibile a driver:** distribuzione centralizzata tramite `forge_deploy` verso destinazioni configurabili (`local`, `crt`, `sftp`, `adb`, `bootsel`, `openocd`), con gestione di directory temporanee e pulizia a fine esecuzione.
* **Adozione non distruttiva:** `forge_adopt` rileva architettura (`CMakeLists.txt`, `.forge_target`) e linguaggio/modalità (`asm`, `cpp`, `c`) senza sovrascrivere i sorgenti già presenti in `src/`.

---

## Architettura e struttura delle directory

```text
.
├── bin/            # Comandi CLI del ciclo di vita (forge_*, pd_*)
├── lib/sh/         # Funzioni condivise di utilità, validazione e risoluzione
├── etc/            # Configurazioni (settings.conf, targets.conf, destinations.conf, editor, vim)
├── share/          # Template di progetto, snippet e risorse di supporto
├── var/            # Cache, log e aree di lavoro temporanee/runtime
├── base/           # Definizione del container base (Containerfile)
├── qemu/           # Ambienti di emulazione (arm64, riscv64, x86_64, dischi, ISO, binari)
├── pico_cluster/   # Configurazioni e riferimenti per il cluster Pico
├── pico_rp2040/    # Progetti e riferimenti per RP2040
├── pico_rp2350/    # Progetti e riferimenti per RP2350
├── pizero2w/       # Progetti e test per Raspberry Pi Zero 2 W
├── arm32_nodes/    # Progetti e nodi ARM32
└── x86_64/         # Progetti e test per x86_64 (inclusi test graphics/CRT/DRM)
