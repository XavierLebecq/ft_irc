*This project has been created by skassimi, agleizes and xlebecq.*

# ft_irc

## Description
This project consists of implementing a simplified Internet Relay Chat (IRC) server in C++98.

The server uses TCP/IP communication and handles multiple clients simultaneously using non-blocking I/O.
It reproduces the core behavior of an IRC server allowing users to connect, authenticate, join channels, and exchange messages.

## Features

	- Multiple Clients handling (non-blocking sockets)
	- Authentification system (PASS, NICK, USER)
	- Channel management
	- Private messaging
	- Broadcasting messages to channel members
	- Operator and user roles

### Channel operator commands:

	- KICK
	- INVITE
	- TOPIC
	- MODE
		- 'i'
		- 't'
		- 'k'
		- 'o'
		- 'l'

## Installation

Compile the project using:

```bash
make

