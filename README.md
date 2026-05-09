# minitalk

A small data-exchange program: a **client** sends a string to a **server** using **only UNIX signals** (`SIGUSR1` and `SIGUSR2`).

## Build

```bash
make            # builds both binaries
make clean      # removes .o files
make fclean     # removes .o files and binaries
make re         # rebuilds from scratch
```

Produces two executables: `server` and `client`.

## Usage

In one terminal, start the server:

```bash
$ ./server
12345
```

The number printed is the server's PID. Keep this terminal open.

In another terminal, send a message:

```bash
$ ./client 12345 "Hello, minitalk!"
```

The message will appear in the server's terminal.

## How it works

### Protocol

- The client sends each character of the message bit by bit.
- One signal = one bit:
  - `SIGUSR1` → bit `0`
  - `SIGUSR2` → bit `1`
- Bit order: **LSB-first** (least significant bit sent first).
- A trailing `\0` is sent so the server knows the message has ended.

### Handshake

To prevent signal coalescing (where the kernel may merge identical pending signals), every bit is acknowledged:

1. Client sends one signal (bit) via `kill()`.
2. Client calls `pause()` and waits.
3. Server's handler processes the bit and sends `SIGUSR1` back as an acknowledgment.
4. Client's ack handler sets a flag, `pause()` returns, client moves on to the next bit.

### Server side

- Registered handlers using `sigaction()` with the `SA_SIGINFO` flag, so the handler receives the sender's PID via `siginfo_t->si_pid`.
- A `static unsigned char` accumulator and `static int` bit counter inside the handler reconstruct each byte from 8 incoming signals.
- Every 8 bits, the assembled byte is written to `stdout` via `write()` (async-signal-safe).

### Client side

- Validates `argc == 3` and that the PID argument is a positive integer.
- Walks the message string and the trailing `\0`, sending each char one bit at a time, pausing for an ack between bits.

## Files

| File         | Purpose                                              |
| ------------ | ---------------------------------------------------- |
| `minitalk.h` | Shared header — includes, `t_sigaction` typedef.     |
| `server.c`   | Server: PID print, signal handler, ack-back.         |
| `client.c`   | Client: argument parsing, bit-sending, ack handler.  |
| `Makefile`   | Build rules — `all`, `clean`, `fclean`, `re`.        |

## Allowed functions used

`write`, `kill`, `getpid`, `pause`, `sigemptyset`, `sigaction`, `exit`.

No `printf`, no `strlen`, no `atoi` — all replaced with manual equivalents to stay within the subject's allowed function list.

## Author

mgumberi (42)
