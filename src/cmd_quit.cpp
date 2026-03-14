/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_quit.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/13 16:53:41 by agleizes          #+#    #+#             */
/*   Updated: 2026/03/13 17:25:23 by agleizes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

void FindQuit(std::string cmd, std::string to_find, std::string &str)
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

std::string SplitQuit(std::string cmd)
{
	std::stringstream ss(cmd);
	std::string word;
	std::string str;
	ss >> str;
	FindQuit(cmd, str, word);
	if (word.empty() == false)
		return (std::string("Quit"));
	if (word[0] != ':')
	{
		for (size_t i = 0; i < word.size(); i++)
		{
			if (word[i] == ' ')
			{
				word.erase(word.begin() + i, word.end());
				break;
			}
		}
		word.insert(word.begin(), ':');
	}
	return (word);
}

void Server::QUIT(std::string cmd, int fd)
{
	std::string reason = SplitQuit(cmd);

	for (size_t i = 0; i < Channels.size(); i++)
	{
		if (Channels[i].GetClient(fd) != NULL)
		{
			Channels[i].RemoveClient(fd);
			if (Channels[i].GetClientsNbr() == 0)
				Channels.erase(Channels.begin() + 1);
			else
			{
				std::string word = ":" + GetClient(fd)->GetNickname() + "!~" + GetClient(fd)->GetUsername() + "@localhost QUIT " + reason + "\r\n";
				Channels[i].SendToAllClients(word);
			}
		}
		else if (Channels[i].GetAdmin(fd))
		{
			Channels[i].RemoveAdmin(fd);
			if (Channels[i].GetClientsNbr() == 0)
				Channels.erase(Channels.begin() + i);
			else
			{
				std::string word = ":" + GetClient(fd)->GetNickname() + "!~" + GetClient(fd)->GetUsername() + "@localhost QUIT " + reason + "\r\n";
				Channels[i].SendToAllClients(word);
			}
		}
	}
	std::cout << RED << "Client <" << NO_COLOR << fd << RED << "> Disconnected" << NO_COLOR << std::endl;
	RemoveClientFromChannels(fd);
	RemoveClient(fd);
	RemoveFds(fd);
	close(fd);
}
