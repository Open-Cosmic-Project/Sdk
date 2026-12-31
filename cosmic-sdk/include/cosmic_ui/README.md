# CosmicUI C ABI (`cosmic_ui`)

Interfaz binaria en C (clean-room, `LGPL-2.1-or-later`) diseñada para el SDK oficial de CosmicOS (D-55 / D-49).

- **Cero symlinks**, cero rutas absolutas, cero dependencias de VMs (`napi`, JS, ArkTS, JVM).
- **Handles opacos** y **tablas de funciones versionadas** con comprobación de `sizeof` y `api_version`.
- **Cadenas UTF-8 sin `\0` obligatorio** (`CosmicUI_StringView`) y sin buffers estáticos compartidos en `get_attr`.
- **Tres puertas de D-49 integradas desde el día 1**: accesibilidad (`AT-SPI2` / `AccessKit`), IME (`input-method-v2` / `text-input-v3`) y dirección LTR/RTL (`CosmicUI_Direction`).
- **Materiales adaptativos** (`EXQUISITE` / `GENTLE` / `SMOOTH`) para `glass-core` y superficies `dmabuf` para WebView/Vulkan.
- Espejo Rust sin dependencias en `libs/cosmic-ui-abi`.

## Verificación de cabeceras (CI)

```bash
cc  -std=c11   -Wall -Wextra -Wpedantic -Werror -Iinclude -c tests/abi_check_c.c   -o /dev/null
c++ -std=c++20 -Wall -Wextra -Wpedantic -Werror -Iinclude -c tests/abi_check_cpp.cpp -o /dev/null
```
