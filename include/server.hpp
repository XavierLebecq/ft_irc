/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/15 16:09:29 by agleizes          #+#    #+#             */
/*   Updated: 2026/02/17 17:08:29 by agleizes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP
# define SERVER_HPP

# include "irc.hpp"

// # include <cstring>			// For memset function
// # include <iostream>		// For std::cout, std::cerr
// # include <vector>			// For std::vector
// # include <sys/socket.h>	// For socket functions
// # include <sys/types.h>		// For socket functions too
// # include <netinet/in.h>	// For sockaddr_in
// # include <fcntl.h>			// For fcntl function
// # include <unistd.h>		// For close function
// # include <arpa/inet.h>		// For inet_ntoa function
// # include <poll.h>			// For poll function
// # include <csignal>			// For signal functions
// # include <stdlib.h>		// For atoi function

class Client;
class Channel;
// {
// 	private:
// 		int			fd;
// 		std::string ip;

// 	public:
// 		Client(){};
// 		int getFd() const { return fd; }

// 		void setFd(int fd) { this->fd = fd; }
// 		void setIp(std::string ipadd) { ip = ipadd; }
// };

class Server
{
	private:
		int							port;
		int							server_fd;
		static bool					SignalReceived;
		std::string					password;
		std::vector<Client>			Clients;
		std::vector<Channel>		Channels;
		std::vector<struct pollfd>	fds;
		struct sockaddr_in			address;
		struct sockaddr_in			client_address;
		struct pollfd				new_client;


	public:
		Server();
		~Server();
		Server(const Server &other);
		Server &operator=(const Server &other);

		// Getters
		static bool			isBotfull;
		int 				GetFd();
		int 				GetPort();
		std::string			GetPassword();
		Client				GetClient(int fd);
		Channel				GetChannel(std::string channel_name);

		// Setters
		void				SetFd(int server_fd);
		void				SetPort(int port);
		void				SetPassword(std::string password);


		void				ServerInit(int port, const char *password);
		void				ServerSocket();
		void				AcceptClient();
		void				ReceiveData(int fd);

		static void			SignalHandler(int signal);

		void				CloseServer();
		void				ClearClients(int fd);
};

#endif
