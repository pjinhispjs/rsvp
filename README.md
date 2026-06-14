# RSVP Reader

![rsvp screenshot](screenshots/example.gif)

Rapid Serial Visual Presentation (RSVP) text reader - displays text one word at a time for speed reading.

## Features

### Core Features
- Configurable WPM (words per minute)

## Usage

```bash
# Read from stdin
cat input.txt | ./rsvp

# Specify WPM
cat input.txt | ./rsvp -w 300
```

## Building

See Makefile for build details.

```bash
g++ -o rsvp rsvp_main.cc -lncurses
```
