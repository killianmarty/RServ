# RServ

**RServ** (Rapid Server) is a tool that create an http server / hook server quickly and exposing it to internet from a local PC. This tool was designed for Pentration Testing purposes.

## Installation

First, ensure all the dependecies are installed:
- python3
- python3 http.server module
- cloudflared
- localtunnel


```bash
git clone https://github.com/killianmarty/RServ
cd RServ

g++ -pthread main.cpp -o rserv
```

## Usage

Simply launch `rserv` and follow the prompts.

```bash
./rserv
```

## Disclaimer

This tool is intented for education purposes **only**. The authors are not responsible of your usage of this program.

## Credits

This tool was created by Killian Marty.