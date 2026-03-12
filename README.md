# CosmoWatcher

**CosmoWatcher** is a background telemetry daemon and tactical UI widget built to pull real-time observation data from the James Webb Space Telescope (JWST) and the latest astrophysics preprints from ArXiv.

Built with an infrastructure-first mindset. No heavy web-frameworks, no Electron bloat. Just a pure C++ backend managing state, caching, and network polling, hooked into a frameless, hardware-accelerated QML frontend.

## Philosophy
I build mechanisms, not just user interfaces. This project is a reflection of production-driven development:
- **Autonomous Polling:** Runs quietly in the Windows System Tray.
- **Smart Caching:** A local `CacheManager` ensures we don't spam the MAST API or burn network limits. It tracks state and only triggers updates when new data arrives.
- **SpecOps UI:** High-contrast, strictly hierarchical, monospace-heavy interface. Information density over decorative fluff.

## Installation & Configuration

1. **Download the executable** from the Releases tab.
2. **Get an API Key:** To access JWST telemetry, you need a MAST (Mikulski Archive for Space Telescopes) API token.
    - Go to the [MAST Portal](https://mast.stsci.edu/) or [JWST API](https://jwstapi.com/).
    - Register / Login.
    - Generate an API Token in your account settings.
3. **Set up `conf.ini`:**
   Goto `conf.ini` file in the same directory. Open it and paste your key:
    ```ini
    [API]
    JWST_KEY=your_mast_or_jwst_api_token_here
    ```
Start the application. It will anchor to your desktop and appear in the System Tray.

## Roadmap & Architecture
Current State (v1.0.0): Fully functional Windows release.
The core engine is cross-platform (C++/Qt), but this specific build uses native Windows API hooks for DWM (Desktop Window Manager) to force the widget to the bottom layer of the desktop and integrate with the Shell32 System Tray.

Next Phase (v2.0.0): Linux (Ubuntu) native build. I will adapt the window flags for X11/Wayland compositors and implement standard D-Bus system tray support to achieve the same seamless daemon behavior on Linux.

Maintained by Emilian Erofeevskiy
