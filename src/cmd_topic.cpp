/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_topic.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/16 16:47:10 by agleizes          #+#    #+#             */
/*   Updated: 2026/03/16 18:02:33 by agleizes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

std::string Server::tTopic()
{
	std::time_t current = std::time(NULL);
	std::stringstream res;

	res << current;
	return res.str();
}

std::string Server::GetTopic(std::string &cmd)
{
	size_t pos = cmd.find(":");
	if (pos == std::string::npos)
		return "";
	return cmd.substr(pos);
}

int Server::GetPos(std::string &cmd)
{
	for (int i = 0; i < (int)cmd.size(); i++)
	{
		if (cmd[i] == ':' && (cmd[i - 1] == 32))
			return i;
	}
	return -1;
}

void Server::TOPIC(std::string &cmd, int &fd)
{
	if (cmd == "TOPIC :")
	{
		SendError(461, GetClient(fd)->GetNickname(), fd, " :Not enough parameters\r\n");
		return;
	}

	std::vector<std::string>spt_cmd = Split_cmd(cmd);
	if (spt_cmd.size() == 1)
	{
		SendError(461, GetClient(fd)->GetNickname(), fd, " :Not enough parameters\r\n");
		return;
	}

	std::string nmch = spt_cmd[1].substr(1);
	if (GetChannel(nmch) == NULL)
	{
		SendError(403, "#" + nmch, fd, " :No such channel\r\n");
		return;
	}
	if (GetChannel(nmch)->GetClient(fd) == NULL && GetChannel(nmch)->GetAdmin(fd) == NULL)
	{
		SendError(442, "#" + nmch, fd, " :You're not on that channel\r\n");
		return;
	}
	if (spt_cmd.size() == 2)
	{
		if (GetChannel(nmch)->GetTopicContent() == "")
		{_sendResponse(": 331 " + GetClient(fd)->GetNickname() + " " + "#" + nmch + " :No topic is set\r\n", fd);return;} // RPL_NOTOPIC (331) if no topic is set
		size_t pos = GetChannel(nmch)->GetTopicContent().find(":");
		if (GetChannel(nmch)->GetTopicContent() != "" && pos == std::string::npos)
		{
			_sendResponse(": 332 " + GetClient(fd)->GetNickname() + " " + "#" + nmch + " " + GetChannel(nmch)->GetTopicContent() + "\r\n", fd);			  // RPL_TOPIC (332) if the topic is set
			_sendResponse(": 333 " + GetClient(fd)->GetNickname() + " " + "#" + nmch + " " + GetClient(fd)->GetNickname() + " " + GetChannel(nmch)->GetTime() + "\r\n", fd); // RPL_TOPICWHOTIME (333) if the topic is set
			return;
		}
		else
		{
			size_t pos = GetChannel(nmch)->GetTopicContent().find(" ");
			if (pos == 0)
				GetChannel(nmch)->GetTopicContent().erase(0, 1);
			_sendResponse(": 332 " + GetClient(fd)->GetNickname() + " " + "#" + nmch + " " + GetChannel(nmch)->GetTopicContent() + "\r\n", fd);			  // RPL_TOPIC (332) if the topic is set
			_sendResponse(": 333 " + GetClient(fd)->GetNickname() + " " + "#" + nmch + " " + GetClient(fd)->GetNickname() + " " + GetChannel(nmch)->GetTime() + "\r\n", fd); // RPL_TOPICWHOTIME (333) if the topic is set
			return;
		}
	}

	if (spt_cmd.size() >= 3)
	{
		std::vector<std::string> tmp;
		int pos = GetPos(cmd);
		if (pos == -1 || spt_cmd[2][0] != ':')
		{
			tmp.push_back(spt_cmd[0]);
			tmp.push_back(spt_cmd[1]);
			tmp.push_back(spt_cmd[2]);
		}
		else
		{
			tmp.push_back(spt_cmd[0]);
			tmp.push_back(spt_cmd[1]);
			tmp.push_back(cmd.substr(GetPos(cmd)));
		}

		if (tmp[2][0] == ':' && tmp[2][1] == '\0')
		{SendError(331, "#" + nmch, fd, " :No topic is set\r\n");return;} // RPL_NOTOPIC (331) if no topic is set

		if (GetChannel(nmch)->GetTopicRestricted() && GetChannel(nmch)->GetClient(fd))
		{SendError(482, "#" + nmch, fd, " :You're Not a channel operator\r\n");return;} // ERR_CHANOPRIVSNEEDED (482) if the client is not a channel operator
		else if (GetChannel(nmch)->GetTopicRestricted() && GetChannel(nmch)->GetAdmin(fd))
		{
			GetChannel(nmch)->SetTime(tTopic());
			GetChannel(nmch)->SetTopicContent(tmp[2]);
			std::string rpl;
			size_t pos = tmp[2].find(":");
			if (pos == std::string::npos)
				rpl = ":" + GetClient(fd)->GetNickname() + "!" + GetClient(fd)->GetUsername() + "@localhost TOPIC #" + nmch + " :" + GetChannel(nmch)->GetTopicContent() + "\r\n"; // RPL_TOPIC (332) if the topic is set
			else
				rpl = ":" + GetClient(fd)->GetNickname() + "!" + GetClient(fd)->GetUsername() + "@localhost TOPIC #" + nmch + " " + GetChannel(nmch)->GetTopicContent() + "\r\n"; // RPL_TOPIC (332) if the topic is set
			GetChannel(nmch)->SendToAllClients(rpl);
		}
		else
		{
			std::string rpl;
			size_t pos = tmp[2].find(":");
			if (pos == std::string::npos)
			{
				GetChannel(nmch)->SetTime(tTopic());
				GetChannel(nmch)->SetTopicContent(tmp[2]);
				rpl = ":" + GetClient(fd)->GetNickname() + "!" + GetClient(fd)->GetUsername() + "@localhost TOPIC #" + nmch + " " + GetChannel(nmch)->GetTopicContent() + "\r\n"; // RPL_TOPIC (332) if the topic is set
			}
			else
			{
				size_t poss = tmp[2].find(" ");
				GetChannel(nmch)->SetTopicContent(tmp[2]);
				if (poss == std::string::npos && tmp[2][0] == ':' && tmp[2][1] != ':')
					tmp[2] = tmp[2].substr(1);
				GetChannel(nmch)->SetTopicContent(tmp[2]);
				GetChannel(nmch)->SetTime(tTopic());
				rpl = ":" + GetClient(fd)->GetNickname() + "!" + GetClient(fd)->GetUsername() + "@localhost TOPIC #" + nmch + " " + GetChannel(nmch)->GetTopicContent() + "\r\n"; // RPL_TOPIC (332) if the topic is set
			}
			GetChannel(nmch)->SendToAllClients(rpl);
		}
	}
}
