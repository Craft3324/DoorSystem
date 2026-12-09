# Access Control System

A simple access control system written in C. The program simulates a card reader, an electronically controlled door, and a status lamp. Windows only.

## Features

- Open the door remotely.
- List all registered cards.
- Add new cards.
- Grant or revoke card authorisation.
- Scan cards to check access.
- Show access status using a green or red lamp.

Each card has a card number, authorisation status, and registration date.

## Build and Run

Build the program:

```bash
make
```

Run it:

```bash
./passagesystem
```

Remove compiled files:

```bash
make clean
```

## Project Structure

- `src/` – C source files.
- `include/` – Header files.
- `Makefile` – Builds the program.

## Notes

Cards are stored in memory while the program is running. They are not saved when the program exits. 
