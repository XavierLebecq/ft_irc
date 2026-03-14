/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_part.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/13 16:02:12 by agleizes          #+#    #+#             */
/*   Updated: 2026/03/14 11:19:39 by agleizes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

void FindPart(std::string cmd, std::string to_find, std::string &str)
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

std::string SplitCmdPart_(std::string &cmd, std::vector<std::string> &tmp)
{
	std::stringstream ss(cmd);
	std::string str;
	std::string word;
	int i = 2;
	while (ss >> word && i > 0)
	{
		tmp.push_back(word);
		i = i - 1;
	}
	if (tmp.size() != 2)
		return (std::string(""));
	FindPart(cmd, tmp[1], str);
	return (str);
}

int Server::SplitCmdPart(std::string cmd, std::vector<std::string> &tmp, std::string &reason, int fd)
{
	reason = SplitCmdPart_(cmd, tmp);
	if (tmp.size() < 2)
	{
		tmp.clear();
		return (0);
	}
	tmp.erase(tmp.begin());
	std::string str = tmp[0];
	std::string str2;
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
		reason.erase(reason.begin());
	else
	{
		for (size_t i = 0; i < reason.size(); i++)
		{
			if (*(reason.begin() + i) == '#')
				tmp[i].erase(tmp[i].begin());
			else
			{
				SendError(403, GetClient(fd)->GetNickname(), tmp[i], GetClient(fd)->GetFd(), " :No such channel\r\n");
				tmp.erase(tmp.begin() + i--);
			}
		}
	}
	return (1);
}

void Server::PART(std::string cmd, int fd)
{
	std::vector<std::string> tmp;
	std::string reason;
	if (SplitCmdPart(cmd, tmp, reason, fd) == 0)
	{
		SendError(461, GetClient(fd)->GetNickname(), GetClient(fd)->GetFd(), " :Not enough parameters\r\n");
		return ;
	}
	for (size_t i = 0; i < tmp.size(); i++)
	{
		bool flag = false;
		for (size_t j = 0; j < this->Channels.size(); j++)
		{
			if (this->Channels[j].GetName() == tmp[i])
			{
				flag = true;
				if (Channels[j].GetClient(fd) != NULL || Channels[j].GetAdmin(fd) != NULL)
				{
					SendError(442, GetClient(fd)->GetNickname(), "#" + tmp[i], GetClient(fd)->GetFd(), " :You're not on that channel\r\n");
					continue ;
				}
				std::stringstream ss;
				ss << ":" << GetClient(fd)->GetNickname() << "!~" << GetClient(fd)->GetUsername() << "@localhost PART #" << tmp[i];
				if (reason.empty() == false)
					ss << " :" << reason << "\r\n";
				else
					ss << "\r\n";
				Channels[j].SendToAllClients(ss.str());
				if (Channels[j].GetAdmin(Channels[j].GetClientInChannel(GetClient(fd)->GetNickname())->GetFd()) != NULL)
					Channels[j].RemoveAdmin(GetClient(fd)->GetFd());
				else
					Channels[j].RemoveClient(GetClient(fd)->GetFd());
				if (Channels[j].GetClientsNbr() == 0)
					Channels.erase(Channels.begin() + j);
			}
		}
	if (flag == false)
		SendError(403, GetClient(fd)->GetNickname(), "#" + tmp[i], GetClient(fd)->GetFd(), " :No such channel\r\n");
	}
}
