# third_party layout

将第三方库按下列结构放入：

- SDL2/
  - Windows 开发包（推荐）：`include/`, `lib/`, `bin/`
- glad/
  - 必需：`include/glad/glad.h`, `include/KHR/khrplatform.h`, `src/glad.c`
- nuklear/
  - 可选：`nuklear.h`
- nuklear_backend/
  - 可选：`nuklear_sdl_gl3.c`, `nuklear_sdl_gl3.h`

说明：
- 命令行程序 `BankSystem` 不依赖这些目录。
- 仅当 SDL2 + OpenGL + glad 就绪时，才会生成 GUI 程序 `BankSystemGUI`。
