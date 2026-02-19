/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/15 20:16:38 by agleizes          #+#    #+#             */
/*   Updated: 2026/02/19 21:50:23 by agleizes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

bool Server::SignalReceived = false;

Server::Server()
{
	this->server_fd = -1;
}

Server::~Server()
{}

Server::Server(const Server &other)
{
	*this = other;
}

Server &Server::operator=(const Server &other)
{
	if (this != &other)
	{
		this->port = other.port;
		this->server_fd = other.server_fd;
		this->password = other.password;
		this->Clients = other.Clients;
		this->Channels = other.Channels;
		this->fds = other.fds;
		this->isBotfull = other.isBotfull;
	}
	return *this;
}

// Getters
int Server::GetPort()
{
	return this->port;
}

int Server::GetFd()
{
	return this->server_fd;
}

/******************** */
// je dois continuer encore ici
/******************** */


void Server::SignalHandler(int signal)
{
	(void)signal; // Unused parameter
	std::cout << BLUE << "\nSignal received" << NO_COLOR << std::endl;
	Server::SignalReceived = true;
}

void Server::ServerSocket()
{
	int en = 1;
	struct sockaddr_in	address;
	struct pollfd		server_pollfd;

	address.sin_family = AF_INET;			// IPv4
	address.sin_port = htons(this->port);	// Convert port to network byte order
	address.sin_addr.s_addr = INADDR_ANY;	// Listen on all interfaces

	server_fd = socket(AF_INET, SOCK_STREAM, 0);	// Create the server socket
	if (server_fd == -1)
		throw(std::runtime_error("Failed to create socket"));

	if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &en, sizeof(en)) == -1)
		throw(std::runtime_error("Failed to set socket options SO_REUSEADDR on server socket"));
	if (fcntl(server_fd, F_SETFL, O_NONBLOCK) == -1)
		throw(std::runtime_error("Failed to set socket options O_NONBLOCK on server socket"));
	if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) == -1)
		throw(std::runtime_error("Failed to bind socket"));
	if (listen(server_fd, SOMAXCONN) == -1)
		throw(std::runtime_error("Failed to listen on socket"));

	server_pollfd.fd = server_fd;
	server_pollfd.events = POLLIN;
	server_pollfd.revents= 0;
	fds.push_back(server_pollfd);
}

void Server::ServerInit(int port, const char *password)
{
	this->port = port;
	char password_buffer[100];
	strncpy(password_buffer, password, sizeof(password_buffer) - 1);
	password_buffer[sizeof(password_buffer) - 1] = '\0';	// Ensure null-termination

	ServerSocket();

	std::cout << GREEN << "Server <" << server_fd << " > Connected" << NO_COLOR << std::endl;
	std::cout << CYAN << "Port: " << NO_COLOR << this->port << std::endl;
	std::cout << CYAN << "Password: " << NO_COLOR << this->password << std::endl;
	std::cout << CYAN << "Waiting for clients..." << NO_COLOR << std::endl;

	while (Server::SignalReceived == false)
	{
		if ((poll(&fds[0], fds.size(), -1) == -1) && Server::SignalReceived == false)
			throw(std::runtime_error("poll() failed"));

		for (size_t i = 0; i < fds.size(); i++)
		{
			if (fds[i].revents & POLLIN)
			{
				if (fds[i].fd == server_fd)
					AcceptClient();
				else
					ReceiveData(fds[i].fd);
			}
		}
	}
	CloseServer();
}

void Server::AcceptClient()
{
	Client newClient;
	struct sockaddr_in client_address;
	struct pollfd client_pollfd;
	socklen_t client_len = sizeof(client_address);

	int client_fd = accept(server_fd, (struct sockaddr *)&(client_address), &client_len);
	if (client_fd == -1)
	{
		std::cerr << RED << "Failed to accept client connection" << NO_COLOR << std::endl;
		return;
	}
	if (fcntl(client_fd, F_SETFL, O_NONBLOCK) == -1)
	{
		std::cerr << RED << "fcntl() failed" << NO_COLOR << std::endl;
		return;
	}

	client_pollfd.fd = client_fd;
	client_pollfd.events = POLLIN;
	client_pollfd.revents = 0;

	newClient.setFd(client_fd);
	newClient.setIp(inet_ntoa(client_address.sin_addr));
	Clients.push_back(newClient);
	fds.push_back(client_pollfd);

	std::cout << GREEN << "Client <" << NO_COLOR << client_fd << GREEN << "> Connected" << NO_COLOR << std::endl;
}

void Server::ReceiveData(int fd)
{
	char buffer[1024];
	memset(buffer, 0, sizeof(buffer));

	ssize_t bytes = recv(fd, buffer, sizeof(buffer) - 1, 0);

	if (bytes <= 0)
	{
		std::cout << RED << "Client <" << NO_COLOR << fd << RED << "> Disconnected" << NO_COLOR << std::endl;
		ClearClients(fd);
		close(fd);
	}
	else
	{
		buffer[bytes] = '\0';
		std::cout << YELLOW << "Client <" << NO_COLOR << fd << YELLOW << "> Sent: " << NO_COLOR << buffer << std::endl;
	}
}

// [EN] Clears the client from the server's client list and pollfd list when a client disconnects or an error occurs.
// [FR] Efface le client de la liste des clients du serveur et de la liste pollfd lorsqu'un client se déconnecte ou qu'une erreur se produit.
void Server::ClearClients(int fd)
{
	for (size_t i = 0; i < fds.size(); ++i)
	{
		if (fds[i].fd == fd)
		{
			fds.erase(fds.begin() + i);
			break;
		}
	}
	for (size_t i = 0; i < Clients.size(); ++i)
	{
		if (Clients[i].getFd() == fd)
		{
			Clients.erase(Clients.begin() + i);
			break;
		}
	}
}

void Server::CloseServer()
{
	for (size_t i = 0; i < Clients.size(); i++)
	{
		std::cout << RED << "Client <"<< NO_COLOR << Clients[i].getFd() << RED << "<< Disconnected" << NO_COLOR << std::endl;
		close(Clients[i].getFd());
	}
	if (server_fd != -1)
	{
		std::cout << RED << "Server <"<< NO_COLOR << server_fd << RED << "<< Disconnected" << NO_COLOR << std::endl;
		close(server_fd);
	}
}
