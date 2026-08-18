# Motor genérico estilo "GB RPG" para PS2

Esqueleto de motor 2D (overworld + batalla por turnos) para PlayStation 2,
usando PS2SDK + gsKit. Pensado como base de aprendizaje para portear la
**lógica y arquitectura** de un RPG estilo Game Boy — no incluye contenido
protegido por copyright de ningún juego comercial (mapas, sprites, texto
o datos de criaturas reales). Todo el contenido de ejemplo es inventado.

## Qué incluye

- `src/main.c` — loop principal y máquina de estados (overworld/batalla)
- `src/input.c` — lectura de pad vía libpad
- `src/tilemap.c` — mapa de tiles, colisiones, movimiento del jugador,
  encuentros aleatorios en "pasto alto" (mecánica genérica, no exclusiva
  de ningún juego)
- `src/battle.c` — batalla por turnos simplificada (ataque, HP, daño)

## Cómo compilar (recomendado: Docker)

No hace falta instalar el toolchain MIPS a mano. Usá la imagen oficial:

```bash
docker pull ps2dev/ps2dev
docker run --rm -v "$(pwd)":/src -w /src ps2dev/ps2dev make
```

Esto genera `pokegb.elf` en la raíz del proyecto.

## Cómo probarlo

**Opción A — Emulador (recomendado para iterar rápido):**
1. Descargá [PCSX2](https://pcsx2.net/) (necesitás un BIOS de PS2 legalmente
   obtenido de tu propia consola).
2. Abrí `pokegb.elf` directo desde PCSX2 (File → Run ELF).

**Opción B — Hardware real:**
1. Necesitás una PS2 con Free MCBoot instalado (softmod para correr homebrew).
2. Usá [PS2Link](https://github.com/ps2dev/ps2link) para cargar el ELF por
   red sin necesidad de quemar discos, ideal para debug.

## Controles (demo)

- D-Pad: moverse por el mapa
- X: interactuar / iniciar batalla de prueba al pisar pasto alto (o forzado
  con la tecla en la demo)
- El pasto alto (verde oscuro) tiene ~12% de probabilidad de encuentro por paso

## Próximos pasos sugeridos

1. **Fuente bitmap**: cargar una textura con una fuente 8x8 en gsKit para
   poder mostrar texto real (nombres, diálogo, menú de batalla) — ahora
   mismo el estado se ve solo con barras de color.
2. **Sprites reales**: reemplazar los rectángulos de color por texturas
   cargadas desde archivos (gsKit soporta PNG/BMP vía convertidores).
3. **Carga de mapas desde archivo**: en vez de `tilemap_load_demo()`
   hardcodeado, leer un formato propio (JSON/binario) desde la memory card
   o el propio ELF, para poder diseñar mapas sin recompilar.
4. **Tus propios datos de criaturas/mapas**: diseñá los tuyos desde cero
   (nombres, sprites, stats) en vez de replicar los de un juego existente,
   así el proyecto es 100% tuyo y sin riesgo de copyright.
5. **Guardado**: usar `libmc` para guardar progreso en memory card.

## Nota legal

Este esqueleto es intencionalmente genérico. Si tu plan era reproducir el
contenido exacto de Pokémon Red/Blue (mapas, Pokédex, sprites, texto), esa
parte queda fuera de lo que puedo generar por tratarse de contenido con
copyright de Nintendo/Game Freak/Creatures, incluso en un proyecto personal
no comercial. La arquitectura de arriba te sirve igual como base técnica;
el contenido específico lo tenés que crear vos con tus propios diseños.
