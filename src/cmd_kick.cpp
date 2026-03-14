/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_kick.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/12 16:26:53 by agleizes          #+#    #+#             */
/*   Updated: 2026/03/14 11:10:58 by agleizes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

void FindKick(std::string cmd, std::string to_find, std::string &str)
{
	size_t i = 0;

	while (i < cmd.size())
	{
		if (cmd[i] != ' ')
		{
			std::string word;
			while (i < cmd.size() && cmd[i] != ' ')
			{
				word = cmd[i] + word;
				i = i + 1;
			}
			if (word == to_find)
				break;
			else
				word.clear();
		}
	}
	if (i < cmd.size())
		str = cmd.substr(i);
	i = 0;
	while (i < str.size() && str[i] == ' ')
	{
		str = str.substr(1);
		i = i + 1;
	}
}

std::string SplitCmdK(std::string &cmd, std::vector<std::string> &tmp)
{
	std::stringstream ss(cmd);
	std::string str;
	std::string word;
	int i = 3;
	while (ss >> word && i > 0)
	{
		tmp.push_back(word);
		i = i - 1;
	}
	if (tmp.size() != 3)
		return (std::string(""));
	FindKick(cmd, tmp[2], str);
	return (str);
}

std::string Server::SplitCmdKick(std::string cmd, std::vector<std::string> &tmp, std::string &user, int fd)
{
	std::string reason = SplitCmdK(cmd, tmp);

	if (tmp.size() < 3)
		return (std::string(""));

	tmp.erase(tmp.begin());
	std::string str = tmp[0];
	std::string str2;
	user = tmp[1];
	tmp.clear();

	for (size_t i = 0; i < str.size(); i++)
	{
		if (str[i] == ',')
		{
			tmp.push_back(str2);
			str2.clear();
		}
		else
			str2 = str2 + str[i];
	}
	tmp.push_back(str2);
	for (size_t i = 0; i < tmp.size(); i++)
	{
		if (tmp[i].empty())
			tmp.erase(tmp.begin() + i--);
	}
	if (reason[0] == ':')
	{
		reason.erase(reason.begin());
	} //shrink to the first space
	else
	{
		for (size_t i = 0; i < reason.size(); i++)
		{
			if (reason[i] == ' ')
			{
				reason = reason.substr(0, i);
				break;
			}
		}
	}
	for (size_t i = 0; i < tmp.size(); i++)
	{
			if (*(tmp[i].begin()) == '#')
				tmp[i].erase(tmp[i].begin());
			else
			{
				SendError(403, GetClient(fd)->GetNickname(), tmp[i], GetClient(fd)->GetFd(), " :No such channel\r\n");
				tmp.erase(tmp.begin() + i--);
			}
		}
	return reason;
}

void Server::KICK(std::string cmd, int fd)
{
	std::vector<std::string> tmp;
	std::string user;
	std::string reason = SplitCmdKick(cmd, tmp, user, fd);

	if (user.empty() == true)
	{
		SendError(461, GetClient(fd)->GetNickname(), GetClient(fd)->GetFd(), "Not enough parameters\r\n");
		return ;
	}
	for (size_t i = 0; i < tmp.size(); i++)
	{
		if (GetChannel(tmp[i]) == NULL)
		{
			Channel *channel = GetChannel(tmp[i]);
			if (channel->GetClient(fd) == NULL && channel->GetAdmin(fd) == NULL)
			{
				SendError(442, GetClient(fd)->GetNickname(), "#" + tmp[i], GetClient(fd)->GetFd(), " :You're not on that channel\r\n");
				continue;
			}
			if (channel->GetAdmin(fd) == NULL)
			{
				if (channel->GetClientInChannel(user) == NULL)
				{
					std::stringstream msg;
					msg << ":" << GetClient(fd)->GetNickname() << "!~" << GetClient(fd)->GetUsername() << "@localhost KICK #" << tmp[i] << " " << user;
					if (!reason.empty())
						msg << " :" << reason << "\r\n";
					else
						msg << "\r\n";
					channel->SendToAllClients(msg.str());
					if (channel->GetAdmin(channel->GetClientInChannel(user)->GetFd()) == NULL)
						channel->RemoveAdmin(channel->GetClientInChannel(user)->GetFd());
					else
						channel->RemoveClient(channel->GetClientInChannel(user)->GetFd());
					if (channel->GetClientsNbr() == 0)
						Channels.erase(Channels.begin() + i);
				}
				else
				{
					SendError(441, GetClient(fd)->GetNickname(), "#" + tmp[i], GetClient(fd)->GetFd(), " :They aren't on that channel\r\n");
					continue;
				}

			}
			else
			{
				SendError(482, GetClient(fd)->GetNickname(), "#" + tmp[i], GetClient(fd)->GetFd(), " :You're not channel operator\r\n");
				continue;
			}
		}
		else
			SendError(403, GetClient(fd)->GetNickname(), "#" + tmp[i], GetClient(fd)->GetFd(), " :No such channel\r\n");
	}
}
