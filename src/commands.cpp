/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   commands.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/11 00:08:18 by xlebecq           #+#    #+#             */
/*   Updated: 2026/03/17 11:07:59 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/server.hpp"

void	Server::JOIN(std::string cmd, int fd)
{
	(void)cmd;
	(void)fd;
}

void	Server::Mode_cmd(std::string &cmd, int fd)
{
	(void)cmd;
	(void)fd;
}

void	Server::PRIVMSG(std::string cmd, int fd)
{
	(void)cmd;
	(void)fd;
}
