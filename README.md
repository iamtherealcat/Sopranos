# Sopranos

![Sopranos menu and interactive 3D preview](docs/preview.jpg)

Switch from dark to light with a circular wipe across the menu and its floating 3D preview. Sopranos pairs four monochrome scenes with drifting smoke, translucent panels and adjustable blur.

| Dark theme | Light theme | Backgrounds | Profiles |
| --- | --- | --- | --- |
| ![Dark theme](docs/dark-theme.png) | ![Light theme](docs/light-theme.png) | ![Backgrounds](docs/backgrounds.png) | ![Profiles](docs/profiles.png) |

## Try it

- Press **Space** to skip the opening sequence. Click the sun or moon near the bottom of the sidebar to change themes. Click again during the transition to reverse it.
- Open **Visuals** to see the 3D preview. Drag its header to move it. Switch between **Enemies** and **Friends** or click a row’s three dots for more options.
- Open **Settings → Menu Settings** to choose a background, adjust the card blur and move the status display.
- Drag the character to rotate it, scroll to zoom and double-click to reset the view. **Ctrl + wheel** scales the menu. **F11** restores the default scale.

All controls use local sample data. The application runs independently of games and online services.

## Build on Windows

1. Clone the repository or extract the entire source ZIP.
2. Open [Sopranos.sln](Sopranos.sln) in Visual Studio 2026 with **Desktop development with C++**, the v145 toolset and a Windows SDK installed.
3. Choose **Release | x64** and press **Ctrl+F5**. The build embeds the fonts, icons, avatar and 3D model in `bin/Release/Sopranos.exe`.

Run `.\build.ps1 -Test` from PowerShell in the repository root to build the solution and run the offline smoke, input and window checks.

## Source layout

Start with [gui.cpp](framework/gui.cpp) for the interface or [main.cpp](framework/main.cpp) for the Windows host. The [project](framework/Sopranos.vcxproj) groups [headers](framework/headers), [rendering helpers](framework/helpers), [widgets](framework/widgets), [settings](framework/settings), [resources](framework/data) and [input tests](framework/tests). The [property sheet](framework/settings/Project.props) defines the build paths.

## Design and licenses

Design reference: [Ostin’s Sopranos showcase](https://www.youtube.com/watch?v=rGGeXHYA_tI). Standalone C++20 and DirectX 11 implementation by [Code Engine](https://discord.gg/f2JN3Uxuhp). See [third-party licenses](LICENSES.md).
