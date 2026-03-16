/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   channel.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/10 21:21:13 by xlebecq           #+#    #+#             */
/*   Updated: 2026/03/16 19:04:09 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

Channel::Channel()
	: you_can_invite(0), topic(0), key(0), limit(0), topic_restricted(false),
		name(""), password(""), created_at(""), topic_content("") {}

Channel::Channel(Channel const &other)
{
	*this = other;
}

Channel	&Channel::operator=(Channel const &other)
{
	if (this != &other)
	{
		this->you_can_invite = other.you_can_invite;
		this->topic = other.topic;
		this->key = other.key;
		this->limit = other.limit;
		this->topic_restricted = other.topic_restricted;
		this->name = other.name;
		this->password = other.password;
		this->created_at = other.created_at;
		this->topic_content = other.topic_content;
		this->clients = other.clients;
		this->admins = other.admins;
		this->modes = other.modes;
	}
	return (*this);
}

Channel::~Channel() {}

void	Channel::SetInviteOnly(int value)
{
	this->you_can_invite = value;
}

void	Channel::SetTopic(int topic)
{
	this->topic = topic;
}

void	Channel::SetKey(int key)
{
	this->key = key;
}

void	Channel::SetLimit(int limit)
{
	this->limit = limit;
}

void	Channel::SetTopicRestricted(bool value)
{
	this->topic_restricted = value;
}

void	Channel::SetName(std::string name)
{
	this->name = name;
}

void	Channel::SetPassword(std::string password)
{
	this->password = password;
}

void	Channel::SetCreatedAt(std::string created_at)
{
	this->created_at = created_at;
}

void	Channel::SetTopicContent(std::string topic_content)
{
	this->topic_content = topic_content;
}

void	Channel::SetModesAtindex(size_t index, bool mode_value)
{
	if (index < this->modes.size())
		this->modes[index].second = mode_value;
}

void	Channel::SetTime(std::string time)
{
	this->time_creation = time;
}

void	Channel::Set_CreationTime()
{
	std::time_t _time = std::time(NULL);
	std::ostringstream oss;
	oss << _time;
	this->created_at = std::string(oss.str());
}

int	Channel::GetInviteOnly()
{
	return (this->you_can_invite);
}

int	Channel::GetTopic()
{
	return (this->topic);
}

int	Channel::GetKey()
{
	return (this->key);
}

int	Channel::GetLimit()
{
	return (this->limit);
}

int	Channel::GetClientsNbr()
{
	return (this->clients.size() + this->admins.size());
}

bool	Channel::GetTopicRestricted()
{
	return (this->topic_restricted);
}

bool	Channel::GetModeValueAtIndex(size_t index)
{
	if (index < this->modes.size())
		return (this->modes[index].second);
	return (false);
}

bool	Channel::ClientInChannel(std::string &nickname)
{
	for (size_t	i = 0; i < this->clients.size(); i++)
		if (this->clients[i].GetNickname() == nickname)
			return (true);
	for (size_t i = 0; i < this->admins.size(); i++)
		if (this->admins[i].GetNickname() == nickname)
			return (true);
	return (false);
}

std::string	Channel::GetTopicContent()
{
	return (this->topic_content);
}

std::string Channel::GetPassword()
{
	return (this->password);
}

std::string Channel::GetName()
{
	return (this->name);
}

std::string Channel::GetTime()
{
	return (this->time_creation);
}

std::string Channel::GetCreatedAt()
{
	return (this->created_at);
}

std::string	Channel::GetModes()
{
	std::string modeStr = "+";
	
	for (size_t i = 0; i < this->modes.size(); i++)
	{
		if (this->modes[i].second == true)
			modeStr += this->modes[i].first;
	}
	return (modeStr);
}

std::string	Channel::ClientList()
{
	std::string	list;

	for (size_t i = 0; i < this->admins.size(); i++)
	{
		if (!list.empty())
			list += " ";
		list += "@";
		list += this->admins[i].GetNickname();
	}
	for (size_t i = 0; i < this->clients.size(); i++)
	{
		if (!list.empty())
			list += " ";
		list += this->clients[i].GetNickname();
	}
	return (list);
}

Client	*Channel::GetClient(int fd)
{
	for (size_t i = 0; i < this->clients.size(); i++)
		if (this->clients[i].GetFd() == fd)
			return (&this->clients[i]);
	return (NULL);
}

Client	*Channel::GetClientInChannel(std::string nickname)
{
	for (size_t i = 0; i < this->clients.size(); i++)
		if (this->clients[i].GetNickname() == nickname)
			return (&this->clients[i]);
	for (size_t i = 0; i < this->admins.size(); i++)
	{
		if (this->admins[i].GetNickname() == nickname)
			return (&this->admins[i]);
	}
	return (NULL);
}

Client	*Channel::GetAdmin(int fd)
{
	for (size_t i = 0; i < this->admins.size(); i++)
	{
		if (this->admins[i].GetFd() == fd)
			return (&this->admins[i]);
	}
	return (NULL);
}

void	Channel::AddClient(Client newClient)
{
	this->clients.push_back(newClient);
}

void	Channel::AddAdmin(Client newAdmin)
{
	this->admins.push_back(newAdmin);
}

void	Channel::RemoveClient(int fd)
{
	for (size_t i = 0; i < this->clients.size(); i++)
	{
		if (this->clients[i].GetFd() == fd)
		{
			this->clients.erase(this->clients.begin() + i);
			return;
		}
	}
}

void	Channel::RemoveAdmin(int fd)
{
	for (size_t i = 0; i < this->admins.size(); i++)
	{
		if (this->admins[i].GetFd() == fd)
		{
			this->admins.erase(this->admins.begin() + i);
			return;
		}
	}
}

bool	Channel::Change_ClientToAdmin(std::string &nickname)
{
	for (size_t i = 0; i < this->clients.size(); i++)
	{
		if (this->clients[i].GetNickname() == nickname)
		{
			this->admins.push_back(this->clients[i]);
			this->clients.erase(this->clients.begin() + i);
			return (true);
		}
	}
	return (false);
}

bool	Channel::Change_AdminToClient(std::string &nickname)
{
	for (size_t i = 0; i < this->admins.size(); i++)
	{
		if (this->admins[i].GetNickname() == nickname)
		{
			this->clients.push_back(this->admins[i]);
			this->admins.erase(this->admins.begin() + i);
			return (true);
		}
	}
	return (false);
}

void	Channel::SendToAllClients(std::string message)
{
	for (size_t i = 0; i < this->clients.size(); i++)
		send(this->clients[i].GetFd(), message.c_str(), message.size(), 0);
	for (size_t i = 0; i < this->admins.size(); i++)
		send(this->admins[i].GetFd(), message.c_str(), message.size(), 0);
}

void	Channel::SendToAllClientsExceptOne(std::string message, int fd)
{
	for (size_t i = 0; i < this->clients.size(); i++)
		if (this->clients[i].GetFd() != fd)
			send(this->clients[i].GetFd(), message.c_str(), message.size(), 0);
	for (size_t i = 0; i < this->admins.size(); i++)
		if (this->admins[i].GetFd() != fd)
			send(this->admins[i].GetFd(), message.c_str(), message.size(), 0);
}
