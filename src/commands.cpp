/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/11 00:08:18 by xlebecq           #+#    #+#             */
/*   Updated: 2026/03/11 00:14:41 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/server.hpp"

void	Server::QUIT(std::string cmd, int fd)
{
	(void)cmd;
	(void)fd;
}

void	Server::KICK(std::string cmd, int fd)
{
	(void)cmd;
	(void)fd;
}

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

void	Server::PART(std::string cmd, int fd)
{
	(void)cmd;
	(void)fd;
}

void	Server::PRIVMSG(std::string cmd, int fd)
{
	(void)cmd;
	(void)fd;
}

void	Server::INVITE(std::string &cmd, int &fd)
{
	(void)cmd;
	(void)fd;
}
