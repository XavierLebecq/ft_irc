/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/11 00:08:18 by xlebecq           #+#    #+#             */
/*   Updated: 2026/03/14 11:18:50 by agleizes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/server.hpp"

// void	Server::QUIT(std::string cmd, int fd)
// {
// 	(void)cmd;
// 	(void)fd;
// }

// void	Server::KICK(std::string cmd, int fd)
// {
// 	(void)cmd;
// 	(void)fd;
// }

void	Server::JOIN(std::string cmd, int fd)
{
	(void)cmd;
	(void)fd;
}

void	Server::TOPIC(std::string &cmd, int &fd)
{
	(void)cmd;
	(void)fd;
}

void	Server::Mode_cmd(std::string &cmd, int fd)
{
	(void)cmd;
	(void)fd;
}

// void	Server::PART(std::string cmd, int fd)
// {
// 	(void)cmd;
// 	(void)fd;
// }

void	Server::PRIVMSG(std::string cmd, int fd)
{
	(void)cmd;
	(void)fd;
}

// void	Server::INVITE(std::string &cmd, int &fd)
// {
// 	(void)cmd;
// 	(void)fd;
// }
