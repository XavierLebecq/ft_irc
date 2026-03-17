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

	- KICK: remove a client from a channel
	- INVITE: invite a client to a channel
	- TOPIC: change or view the channel topic
	- MODE
		- 'i': invite-only channel
		- 't': restrict topic changes to operators
		- 'k': set/remove channel password
		- 'o': give/remove operator privileges
		- 'l': set/remove user limit

## Installation

Compile the project using:

```bash
make
```

Run the server with:

```bash
./ircserv <port> <password>
```

## Authors

- skassimi
- agleizes
- xlebecq


*This project has been created by skassimi, agleizes and xlebecq.*
