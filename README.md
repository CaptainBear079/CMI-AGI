# CMGS
Chaotic Much Intelligent is an AI project focused on developing AGI. It's also part of the Chaos Code Project.

## By using and/or cloning this repo you agree to the project license


# Installing
To install the program you need to build it using [GNU Make](https://www.gnu.org/software/make/).

## Installing from Installer
### Coming Soon

## Building from Scratch
If you want to build the project from scratch, you first need to download the source.

You can download the source using git or over the GitHub page ([Code -> Local -> Download ZIP](https://github.com/CaptainBear079/CMGS/archive/refs/heads/main.zip))

Then you can install the dependencies with this command:
#### make dependencies
in the directory of the project.

Next you can build the executables. You can just run
#### make
in your terminal/command line.
### If you only need the client or server executable, read the section bellow

## Building the server
You can use:
#### make cmi-server
to build the server executable, it will be stored in "./build/".

## Building the client
You can use:
#### make cmi-client
to build the client executable, it will be stored in "./build/".


# How to use this program
Please read the tutorial in the [documentation](https://github.com/CaptainBear079/CMGS/wiki).

# Documentation
You can find the documentation in the "docs" folder of the project or on [here at GitHub](https://github.com/CaptainBear079/CMGS/wiki).


# Bug report
To report bugs please create an issue [here](https://github.com/CaptainBear079/CMGS/issues/new/choose).


# Dependencies
- [Make](https://www.gnu.org/software/make/) for build automation project.
- [Fast3D](https://github.com/CaptainBear079/Fast3D) for 3D rendering


# Other projects
- [Fast3D](https://github.com/CaptainBear079/Fast3D) our open-source render engine
- [System079](https://github.com/CaptainBear079/System-079) our open-source bootloader and kernel for privacy focused systems
