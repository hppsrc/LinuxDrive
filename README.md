# LinuxDrive

> [!WARNING]
> THIS THING IS UNSTABLE AS F\*CK. It's also the first C/C++/Qt/Linux project I've ever written, so expect some awful code.
>
> It's a sync tool, so it can overwrite or delete files. Don't point it at data you can't afford to lose. Use a test Google account.

A native [Google Drive Desktop](https://support.google.com/a/users/answer/13022292?hl=en) clone for Linux, as close to the original as possible, without being Google's.

Currently, there's not a good Google Drive Desktop for Linux, as far as I know. Rclone and other sync methods are kinda annoying to set up right and reliably.

I decided to make my own Drive Desktop clone for Linux, **_NOT VIBE CODED, but being honest, with a lot of AI assistance_**. Any AI assistance will be marked with model and scope.

This README is a temporary notice until further development status, expected beta.

---

## How it will work

- Two parts: a sync binary in C (auth, sync, mounting) and a Qt/C++ GUI that only shows what the sync tells it.
- Each user creates their own Google Cloud project and API credentials. No shared keys are shipped.

---

## Current roadmap

- [ ] **1. Base code/DriveAPI testing** `[CURRENT]`
- [ ] **2. Basic DriveAPI calls and binary compilation**
- [ ] **3. Service/Daemon**
  - [ ] Daemon
  - [ ] SQLite definition
  - [ ] Sync control
  - [ ] Multi-Account control
  - [ ] Auth Credentials
- [ ] **4. Sync binary internal controls and general behavior**
  - [ ] API definition
  - [ ] SQLite file journaling / Diff control
  - [ ] File name sanitization and control
  - [ ] Sync mirror testing and subtesting
    - [ ] Download: Naming, crashing, errors, conflicts
    - [ ] Upload: File watcher service, diffs, crashing, pausing, journaling
    - [ ] Conflicts
    - [ ] Trashcan Linux/Drive side
  - [ ] CLI based control
- [ ] **5. GUI control**
  - [ ] Basic Qt test + Tray icon
  - [ ] Drive-like UI
  - [ ] Installer?
- [ ] **6. Streaming**
  - [ ] FUSE?
  - [ ] Drive mounting
  - [ ] Reading and syncing on demand
  - [ ] Caching
- [ ] **7. App based integration**
  - [ ] KDE?
  - [ ] Dolphin?

...etc, check Distro/pack/DE roadmap

---

## Distro/package manager/DE roadmap

- [ ] Arch binary + KDE `[CURRENT]`
- [ ] Debian/Deb binary
- [ ] installer.sh
- [ ] XFCE
- [ ] Cinnamon
- [ ] GNOME
- [ ] AppImage
- [ ] AUR
- [ ] Flatpak

---

## Changelog

- 2026-10-14: Initial base code + API testing and GitHub setup

---

## Third-Party Libraries

- [cJSON](https://github.com/DaveGamble/cJSON) by Dave Gamble — MIT License (vendored in `libs/cjson/`)

## License

[GPL 3.0](LICENSE)

## Disclaimer

LinuxDrive is not affiliated with, endorsed by, or sponsored by Google. Google Drive is a trademark of Google LLC.
