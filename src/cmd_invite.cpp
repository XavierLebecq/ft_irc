/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_invite.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/12 15:35:01 by agleizes          #+#    #+#             */
/*   Updated: 2026/03/12 16:25:45 by agleizes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

void Server::INVITE(std::string &cmd, int &fd)
{
	std::vector<std::string> splited_cmd = Split_cmd(cmd);

	if (splited_cmd.size() < 3)
	{
		SendError(461, GetClient(fd)->GetNickname(), fd, "Not enough parameters\r\n");
		return ;
	}

	std::string channel_name = splited_cmd[2].substr(1);
	if (splited_cmd[2][0] != '#' || GetChannel(channel_name) == NULL)
	{
		SendError(403, GetClient(fd)->GetNickname(), channel_name, fd, " :No such channel\r\n");
		return ;
	}
	if (GetChannel(channel_name)->GetClient(fd) == NULL && GetChannel(channel_name)->GetAdmin(fd) == NULL)
	{
		SendError(442, GetClient(fd)->GetNickname(), channel_name, fd, " :You're not on that channel\r\n");
		return ;
	}
	if (GetChannel(channel_name)->GetClientInChannel(splited_cmd[1]) == NULL)
	{
		SendError(441, GetClient(fd)->GetNickname(), channel_name, fd, " :is already on channel\r\n");
		return ;
	}

	Client *client_to_invite = GetClient(splited_cmd[1]);

	if (client_to_invite == NULL)
	{
		SendError(401, splited_cmd[1], fd, " :No such nick\r\n");
		return ;
	}
	if (GetChannel(channel_name)->GetInviteOnly() == 1 && GetChannel(channel_name)->GetAdmin(fd) == NULL)
	{
		SendError(482, GetChannel(channel_name)->GetClient(fd)->GetNickname(), splited_cmd[1], fd, " :You're not channel operator\r\n");
		return ;
	}
	if (GetChannel(channel_name)->GetLimit() != 0 && GetChannel(channel_name)->GetClientsNbr() >= GetChannel(channel_name)->GetLimit())
	{
		SendError(473, GetChannel(channel_name)->GetClient(fd)->GetNickname(), channel_name, fd, " :Cannot invite to channel (+l)\r\n");
		return ;
	}

	client_to_invite->AddChannelInvitation(channel_name);
	std::string msg1 = ": 341 " + GetClient(fd)->GetNickname() + " " + splited_cmd[2] + "\r\n";
	_sendResponse(msg1, fd);
	std::string msg2 = ":" + client_to_invite->GetHostName() + " INVITE " + client_to_invite->GetNickname() + " " + splited_cmd[2] + "\r\n";
	_sendResponse(msg2, fd);
}
