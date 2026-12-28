# GAMING DOS

**A Linux-based, DOS-inspired command-line gaming environment.**

GAMING DOS is an experimental Arch Linux-based distribution featuring a custom command-line shell designed to provide a simple, DOS-inspired interface.

The project's long-term goal is to develop a dedicated gaming-focused operating environment, starting with a Linux-based foundation.

> **Current version:** 0.1.0  
> **Development status:** Experimental

## Features

- Custom GAMING DOS command-line shell.
- DOS-inspired command prompt.
- Automatic login and shell startup.
- Built-in commands:
  - `HELP` — Display available commands.
  - `CLEAR` — Clear the terminal.
  - `VERSION` — Display system version.
  - `CD` — Display the current directory.
  - `CD [directory]` — Change directory.
  - `EXIT` — Exit the shell.
- Execution of external Linux commands.
- Command history with Up and Down arrow navigation.
- BIOS and UEFI boot support.

## Technology

- Base distribution: Arch Linux
- Build system: Archiso
- Primary programming language: C
- Shell and system scripting: Bash / Zsh
- Boot support: BIOS and UEFI

## Screenshots

### GAMING DOS Shell

![GAMING DOS Shell](docs/screenshots/gamingdos-shell.png)

### BIOS Boot

![BIOS Boot](docs/screenshots/bios-boot.png)

### UEFI Boot

![UEFI Boot](docs/screenshots/uefi-boot.png)

## Getting Started

### Requirements

- A 64-bit x86 computer or virtual machine.
- At least 2 GB RAM recommended for initial testing.
- A USB drive or virtual machine capable of booting an ISO.

### Booting the ISO

1. Download the GAMING DOS ISO from the GitHub Releases page.
2. Attach the ISO to a virtual machine or write it to a USB drive.
3. Boot from the ISO.
4. Select the appropriate BIOS or UEFI boot option.
5. Wait for the live environment to start.
6. GAMING DOS should launch automatically.

### Testing in VMware

GAMING DOS v0.1.0 has been tested in VMware Workstation using both BIOS and UEFI firmware configurations.

## Project Structure

```text
GAMING-DOS/
├── profile/       # Archiso configuration
├── src/
│   ├── kernel/    # Future kernel development
│   ├── shell/     # GAMING DOS shell source code
│   └── system/    # System components
├── scripts/       # Build and utility scripts
├── docs/          # Project documentation
├── backups/       # Development backups
├── work/          # Build workspace
└── output/        # Generated ISO images
```

## Building from Source

On an Arch Linux development environment:

```bash
sudo pacman -S archiso
```

Clone the repository:

```bash
git clone https://github.com/ryozu1274/GAMING-DOS.git
cd GAMING-DOS
```

Build the ISO:

```bash
sudo mkarchiso -v \
  -w /tmp/gamingdos-build \
  -o output \
  profile
```

The generated ISO will be available in the `output/` directory.

## Roadmap

- [x] Initial Arch Linux-based live environment.
- [x] Custom C-based command-line shell.
- [x] Automatic shell startup.
- [x] BIOS boot support.
- [x] UEFI boot support.
- [ ] Improve shell functionality.
- [ ] Persistent command history.
- [ ] Develop system management utilities.
- [ ] Explore custom kernel development.
- [ ] Investigate legacy and modern game compatibility.

## Disclaimer

GAMING DOS is an experimental project under active development. It is not currently a standalone custom kernel or a complete DOS-compatible operating system.

Game compatibility and installation to physical hardware have not yet been established.

## License

License information: To be determined.
