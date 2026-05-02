# ChatReactor-Live for OBS Studio

Interactive chat overlay with real-time message display, animations, and multi-platform support for Twitch, YouTube, and Kick.

![Version](https://img.shields.io/badge/version-1.0.0-blue)
![License](https://img.shields.io/badge/license-GPL--3.0-green)
![OBS](https://img.shields.io/badge/OBS-29.0%2B-orange)
![C++](https://img.shields.io/badge/C++-17-blue)

## Features

- **Multi-Platform Support**
  - Twitch chat
  - YouTube Live Chat
  - Kick chat

- **Visual Features**
  - Smooth animations
  - Custom highlight keywords
  - User badges display
  - Avatar support
  - Customizable fonts

- **Message Management**
  - Configurable message limit
  - Scroll speed control
  - Highlight keywords for important messages
  - Filter by user type (subs, mods)

- **Accessibility**
  - Speech-to-text overlay
  - Customizable colors
  - Font size controls

## Installation

### Windows
1. Download `ChatReactorLive.dll`
2. Place in `C:\Program Files\obs-studio\obs-plugins\64bit\`
3. Restart OBS
4. Add ChatReactor-Live as a source

### macOS
1. Download `.so` file
2. Place in `/Applications/OBS.app/Contents/Plugins/`
3. Restart OBS

## Configuration

| Setting | Description | Default |
|---------|-------------|---------|
| Platform | Chat platform to connect | Twitch |
| Max Messages | Number of messages to display | 50 |
| Show Badges | Show user badges | On |
| Show Avatars | Show user avatars | On |
| Font Size | Text size in pixels | 24 |
| Scroll Speed | Message scroll speed | 50 |
| Enable Animations | Smooth message animations | On |
| Highlight Keywords | Comma-separated keywords to highlight | - |

### Highlight Keywords

Enter keywords separated by commas to highlight matching messages:
```
!tip, !donate, moderator, admin
```

## Requirements

- OBS Studio 29.0+
- Windows 10+, macOS 12+, Linux
- Active internet connection for chat

## Donate

[![Donate](https://img.shields.io/badge/PayPal-Donate-blue)](https://www.paypal.com/cgi-bin/webscr?cmd=_donations&business=ramiro.silva.1993%40gmail%2ecom&lc=US&item_name=Support+Open+Source+Development&currency_code=USD)

## Connect With Me

- **[GitHub](https://github.com/RakkoTV)** ⭐
- **[LinkedIn](https://www.linkedin.com/in/ramiro-silva/)** 👥
- **[Instagram](https://www.instagram.com/Rakko.Tech)** 👥
- **[Twitch](https://www.twitch.tv/RakkoTech)** 👥
- **[X/Twitter](https://www.x.com/RakkoTech)** 👥

## License

GPL-3.0 - see [LICENSE](LICENSE)

---

Made with ❤️ by [RakkoTV](https://github.com/RakkoTV)
