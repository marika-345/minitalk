*This project has been created as part of the 42 curriculum by mgumberi.*

# Minitalk

## Description

Minitalk is a small data-exchange program made of two binaries — a **server** and a **client** — that communicate using **only UNIX signals** (`SIGUSR1` and `SIGUSR2`).

The goal is to send an arbitrary string from the client to the server, one bit at a time, by mapping each bit to one of the two allowed signals. The server reconstructs each character from 8 incoming bits and prints the message to standard output.

The project explores low-level POSIX signal handling, bit manipulation, and the synchronization required when transmitting structured data over an inherently unreliable, async-delivery channel.

## Instructions

### Compilation

The project compiles with `cc` using the flags `-Wall -Wextra -Werror`. A `Makefile` is provided.

```bash
make            # builds both binaries
make clean      # removes object files
make fclean     # removes object files and binaries
make re         # rebuilds from scratch
```

This produces two executables at the project root: `server` and `client`.

### Execution

In one terminal, start the server. It will print its PID and then wait silently for incoming signals:

```bash
$ ./server
12345
```

In a second terminal, run the client with the server's PID and the message to send:

```bash
$ ./client 12345 "Hello, minitalk!"
```

The message will appear on the server's terminal as it is decoded. The server keeps running and can receive additional messages from any number of clients without restarting. Stop the server with `Ctrl+C`.

### Error handling

- Client validates that exactly two arguments are supplied and that the PID is a positive integer; otherwise it prints a usage message to `stderr` and exits with status 1.
- Server has no input arguments to validate.

## Technical choices

- **Bit ordering:** least-significant-bit first. The client extracts bits with `(c >> j) & 1` for `j = 0..7`; the server reassembles them with `c |= (bit << bit_index)`.
- **Signal mapping:** `SIGUSR1` carries bit `0`, `SIGUSR2` carries bit `1`.
- **End-of-message:** the client explicitly transmits the trailing `\0` so the server knows when one full message is over.
- **Handshake:** because the kernel does not queue identical pending signals (per the subject's note), every transmitted bit is acknowledged. The server replies with `SIGUSR1` after processing each bit; the client `pause()`s until the ack is received before sending the next bit. The server obtains the client's PID via `SA_SIGINFO` and `siginfo_t->si_pid`.
- **Single global variable:** `g_ack` (a `volatile sig_atomic_t`) is the sole file-scope variable in the client. Its use is justified by the need to signal completion of an ack from a signal handler back to the main control flow — the only safe pattern for this kind of communication.
- **Allowed-functions discipline:** `printf`, `strlen`, and `atoi` are not in the subject's allowed list, so the project provides:
  - `put_pid` (server) — a `write`-based integer-to-string printer for the PID.
  - inline `ft_atoi` (client) — minimal numeric parser.
  - manual `\0`-walk in place of `strlen`.

## Resources

### Documentation

- `man 2 signal` — overview of POSIX signals.
- `man 2 sigaction` — modern signal-handler registration; `SA_SIGINFO` and `siginfo_t`.
- `man 2 kill` — sending signals between processes.
- `man 2 pause` — suspending until a signal arrives.
- `man 7 signal-safety` — list of async-signal-safe functions; explains why `printf` cannot be used inside a handler.
- 42 *Norm* — coding-style rules applied throughout (norminette-checked).

### Concept references

- *The Linux Programming Interface*, Michael Kerrisk — chapters on signal handling and `sigaction`.
- POSIX.1-2017 specification — signal-handling semantics, definition of async-signal-safety.
- Discussions of signal coalescing and the rationale for explicit acknowledgement in bit-level signal transports.

### How AI was used

AI assistance was used as a **conceptual tutor and reviewer**, not a code generator, for the bulk of the project:

- **Concept explanation:** the protocol design (LSB vs MSB ordering, bit extraction with `(c >> j) & 1`, reassembly with `c |= (bit << bit_index)`); how `sigaction` differs from `signal`; why `printf` is unsafe inside a signal handler; the necessity of the handshake to avoid coalesced signals.
- **Code review:** AI flagged duplicate variable declarations, an incorrect bit-placement formula (`c = (c >> bit_index) | bit;` was destroying previously-placed bits), and unsafe use of `printf` inside the handler. The author corrected these by hand after reading the explanations.
- **End-stage delegation (time-pressed):** in the final session, AI generated the handshake plumbing (`SA_SIGINFO`, the client's `g_ack` + `pause()` loop, the server's ack-back via `kill`), the `Makefile`, the inline `ft_atoi` and `put_pid` helpers, the 42 file headers, and the refactor that brought `main` under the 25-line norm limit. Each of these pieces was tested end-to-end and reviewed for correctness before submission.

The author has read every line of the final code, can justify each design decision, and is prepared to modify any part during the defense.

## Author

- **mgumberi** — `mgumberi@student.42.fr`
