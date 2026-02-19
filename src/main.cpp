/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/15 16:08:04 by agleizes          #+#    #+#             */
/*   Updated: 2026/02/16 16:41:40 by agleizes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

int main(int argc, char *argv[])
{
	if (argc != 3)
	{
		std::cerr << RED << "Usage: " << argv[0] << " <port> <password>" << NO_COLOR << std::endl;
		return 1;
	}
	if (std::atoi(argv[1]) <= 0 || std::atoi(argv[1]) > 65535)
	{
		std::cerr << RED << "Error: Invalid port number. Port must be between 1 and 65535." << NO_COLOR << std::endl;
		return 1;
	}
	Server server;
	std::cout << YELLOW << "---- SERVER ----" << NO_COLOR << std::endl;
	try
	{
		signal(SIGINT, Server::SignalHandler);		// Catch signal when user press Ctrl + C in terminal
		signal(SIGQUIT, Server::SignalHandler);		// Catch signal when user press Ctrl + \ in terminal
		server.ServerInit(std::atoi(argv[1]), argv[2]);
	}
	catch (const std::exception &e)
	{
		server.CloseServer();
		std::cerr << RED << "Error: " << e.what() << NO_COLOR << std::endl;
	}
	std::cout << YELLOW << "---- SERVER CLOSED ----" << NO_COLOR << std::endl;
}
