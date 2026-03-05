/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/15 20:16:38 by agleizes          #+#    #+#             */
/*   Updated: 2026/03/05 23:47:40 by agleizes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

bool Server::SignalReceived = false;

Server::Server()
{
	this->server_fd = -1;
}

Server::~Server()
{}

Server::Server(const Server &other)
{
	*this = other;
}

Server &Server::operator=(const Server &other)
{
	if (this != &other)
	{
		this->port = other.port;
		this->server_fd = other.server_fd;
		this->password = other.password;
		this->Clients = other.Clients;
		this->Channels = other.Channels;
		this->fds = other.fds;
		this->isBotfull = other.isBotfull;
	}
	return *this;
}

// Getters
int Server::GetPort()
{
	return this->port;
}

int Server::GetFd()
{
	return this->server_fd;
}

Client *Server::GetClient(int fd)
{
	for (size_t i = 0; i < this->Clients.size(); i++)
	{
		if (this->Clients[i].GetFd() == fd)
			return &this->Clients[i];
	}
	return NULL;
}

Client *Server::GetClient(std::string nickname)
{
	for (size_t i = 0; i < this->Clients.size(); i++)
	{
		if (this->Clients[i].GetNickname() == nickname)
			return &this->Clients[i];
	}
	return NULL;
}

Channel *Server::GetChannel(std::string channel_name)
{
	for (size_t i = 0; i < this->Channels.size(); i++)
	{
		if (this->Channels[i].GetName() == channel_name)
			return &this->Channels[i];
	}
	return NULL;
}


// Setters

void Server::SetFd(int server_fd)
{
	this->server_fd = server_fd;
}

void Server::SetPort(int port)
{
	this->port = port;
}

void Server::SetPassword(std::string password)
{
	this->password = password;
}

std::string Server::GetPassword()
{
	return this->password;
}

void Server::AddClient(Client client)
{
	this->Clients.push_back(client);
}

void Server::AddChannel(Channel channel)
{
	this->Channels.push_back(channel);
}

void Server::AddFds(pollfd fd)
{
	this->fds.push_back(fd);
}

// Remove
void Server::RemoveClient(int fd)
{
	for (size_t i = 0; i < this->Clients.size(); i++)
	{
		if (this->Clients[i].GetFd() == fd)
		{
			this->Clients.erase(this->Clients.begin() + i);
			return;
		}
	}
}

void Server::RemoveChannel(std::string channel_name)
{
	for (size_t i = 0; i < this->Channels.size(); i++)
	{
		if (this->Channels[i].GetName() == channel_name)
		{
			this->Channels.erase(this->Channels.begin() + i);
			return;
		}
	}
}

void Server::RemoveFds(int fd)
{
	for (size_t i = 0; i < this->fds.size(); i++)
	{
		if (this->fds[i].fd == fd)
		{
			this->fds.erase(this->fds.begin() + i);
			return;
		}
	}
}

void Server::RemoveClientFromChannels(int fd)
{
	for (size_t i = 0; i < this->Channels.size(); i++)
	{
		int flag = 0;
		if (Channels[i].GetClient(fd) != NULL)
		{
			Channels[i].RemoveClient(fd);
			flag = 1;
		}
		else if (Channels[i].GetAdmin(fd) != NULL)
		{
			Channels[i].RemoveAdmin(fd);
			flag = 1;
		}
		if (Channels[i].GetClientsNbr() == 0)
		{
			Channels.erase(Channels.begin() + i);
			i--;
			continue;
		}
		if (flag == 1)
		{
			std::string msg = ":" + GetClient(fd)->GetNickname() + "!~" + GetClient(fd)->GetUsername() + "@localhost QUIT Quit\r\n";
			Channels[i].SendToAllClients(msg);
		}
	}
}

// Send errors
void Server::SendError(int code, std::string clientname, int fd, std::string message)
{
	std::stringstream response;
	response << ":localhost " << code << " " << clientname << " " << message;
	std::string response_str = response.str();
	if (send(fd, response_str.c_str(), response_str.size(), 0) == -1)
		std::cerr << "send() failed" << std::endl;
}

void Server::SendError(int code, std::string clientname, std::string channelname, int fd, std::string message)
{
	std::stringstream response;
	response << ":localhost " << code << " " << clientname << " #" << channelname << " " << message;
	std::string response_str = response.str();
	if (send(fd, response_str.c_str(), response_str.size(), 0) == -1)
		std::cerr << "send() failed" << std::endl;
}

void Server::_sendReponse(std::string response, int fd)
{
	if (send(fd, response.c_str(), response.size(), 0) == -1)
		std::cerr << "Response send() failed" << std::endl;
}


// Close signal
bool Server::SignalReceived =false;

void Server::SignalHandler(int signal)
{
	(void)signal;
	std::cout << std::endl << BLUE << "Signal received" << NO_COLOR << std::endl;
	Server::SignalReceived = true;
}

void Server::Close_fds()
{
	for (size_t i = 0; i < Clients.size(); i++)
	{
		std::cout << RED << "Client <" << Clients[i].GetFd() << "> Disconnected" << NO_COLOR << std::endl;
		close(Clients[i].GetFd());
	}
	if (server_fd != -1)
	{
		std::cout << RED << "Server <" << server_fd << "> Disconnected" << NO_COLOR << std::endl;
		close(server_fd);
	}
}

void Server::Init(int port, std::string password)
{
	this->password = password;
	this->port = port;
	this->Set_server_socket();

	std::cout << GREEN << "Server <" << server_fd << " > Connected" << NO_COLOR << std::endl;
	std::cout << CYAN << "Waiting for clients..." << NO_COLOR << std::endl;

	while (Server::SignalReceived == false)
	{
		if ((poll(&fds[0], fds.size(), -1) == -1) && Server::SignalReceived == false)
			throw(std::runtime_error("poll() failed"));

		for (size_t i = 0; i < fds.size(); i++)
		{
			if (fds[i].revents & POLLIN)
			{
				if (fds[i].fd == server_fd)
					this->AcceptClient();
				else
					this->ReceiveData(fds[i].fd);
			}
		}
	}
	Close_fds();
}

void Server::Set_server_socket()
{
	int en = 1;
	address.sin_family = AF_INET;
	address.sin_addr.s_addr = INADDR_ANY;
	address.sin_port = htons(port);
	server_fd = socket(AF_INET, SOCK_STREAM, 0);

	if (server_fd == -1)
		throw(std::runtime_error("failed to create socket"));
	if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &en, sizeof(en)) == -1)
		throw(std::runtime_error("failed to set options SO_REUSEADDR on socket"));
	if (fcntl(server_fd, F_SETFL, O_NONBLOCK) == -1)
		throw(std::runtime_error("failed to set options O_NONBLOCK on socket"));
	if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) == -1)
		throw(std::runtime_error("failed to bind socket"));
	if (listen(server_fd, SOMAXCONN) == -1)
		throw(std::runtime_error("failed to listen()"));
	new_client.fd = server_fd;
	new_client.events = POLLIN;
	new_client.revents = 0;
	fds.push_back(new_client);
}

void Server::AcceptClient()
{
	Client cli;
	memset(&client_address, 0, sizeof(client_address));
	socklen_t client_len = sizeof(client_address);
	int client_fd = accept(server_fd, (sockaddr *)&(client_address), &client_len);

	if (client_fd == -1)
	{
		std::cerr << RED << "Failed to accept client connection" << NO_COLOR << std::endl;
		return;
	}
	if (fcntl(client_fd, F_SETFL, O_NONBLOCK) == -1)
	{
		std::cerr << RED << "fcntl() failed" << NO_COLOR << std::endl;
		return;
	}

	new_client.fd = client_fd;
	new_client.events = POLLIN;
	new_client.revents = 0;

	cli.SetFd(client_fd);
	cli.SetIp(inet_ntoa(client_address.sin_addr));
	Clients.push_back(cli);
	fds.push_back(new_client);

	std::cout << GREEN << "Client <" << NO_COLOR << client_fd << GREEN << "> Connected" << NO_COLOR << std::endl;
}

void Server::ReceiveData(int fd)
{
	std::vector<std::string> cmd;
	char buffer[1024];
	memset(buffer, 0, sizeof(buffer));
	Client *client = GetClient(fd);
	ssize_t bytes = recv(fd, buffer, sizeof(buffer) - 1, 0);

	if (bytes <= 0)
	{
		std::cout << RED << "Client <" << NO_COLOR << fd << RED << "> Disconnected" << NO_COLOR << std::endl;
		RemoveClientFromChannels(fd);
		RemoveClient(fd);
		RemoveFds(fd);
		close(fd);
	}
	else
	{
		client->SetBuffer(buffer);
		if (client->GetBuffer().find("\r\n") != std::string::npos)
			return;
		cmd = Split_recivedBuffer(client->GetBuffer());
		for (size_t i = 0; i < cmd.size(); i++)
			this->Parse_cmd(cmd[i], fd);
		if (GetClient(fd) != NULL)
			GetClient(fd)->ClearBuffer();
	}
}

std::vector<std::string> Server::Split_recivedBuffer(std::string str)
{
	std::vector<std::string> cmd;
	std::istringstream stm(str);
	std::string line;

	while (std::getline(stm, line))
	{
		size_t pos = line.find_first_of("\r\n");
		if (pos != std::string::npos)
			line = line.substr(0, pos);
		cmd.push_back(line);
	}
	return cmd;
}

std::vector<std::string> Server::Split_cmd(std::string &str)
{
	std::vector<std::string> cmd;
	std::istringstream stm(str);
	std::string word;

	while (stm >> word)
	{
		cmd.push_back(word);
		word.clear();
	}
	return cmd;
}

bool Server::NotRegistered(int fd)
{
	if (GetClient(fd) == NULL ||
		GetClient(fd)->GetNickname().empty() ||
		GetClient(fd)->GetNickname() == "*" ||
		GetClient(fd)->GetLogedin() == false)
		return true;
	return false;
}

void Server::_sendReponse(std::string response, int fd)
{
	if (send(fd, response.c_str(), response.size(), 0) == -1)
		std::cerr << "Response send() failed" << std::endl;
}

void Server::Parse_cmd(std::string &cmd, int fd)
{
	if (cmd.empty())
		return;
	std::vector<std::string> token = Split_cmd(cmd);
	size_t found = cmd.find_first_not_of(" \t\v");
	if (found != std::string::npos)
		cmd = cmd.substr(found);

	if(token.size() && (token[0] == "BONG" || token[0] == "bong"))
		return;
	if(token.size() && (token[0] == "PASS" || token[0] == "pass"))
		Client_authen(fd, cmd);
	else if (token.size() && (token[0] == "NICK" || token[0] == "nick"))
		Set_Nickname(cmd,fd);
	else if(token.size() && (token[0] == "USER" || token[0] == "user"))
		Set_Username(cmd, fd);
	else if (token.size() && (token[0] == "QUIT" || token[0] == "quit"))
		QUIT(cmd,fd);
	else if(NotRegistered(fd))
	{
		if (token.size() && (token[0] == "KICK" || token[0] == "kick"))
			KICK(cmd, fd);
		else if (token.size() && (token[0] == "JOIN" || token[0] == "join"))
			JOIN(cmd, fd);
		else if (token.size() && (token[0] == "TOPIC" || token[0] == "topic"))
			TOPIC(cmd, fd);
		else if (token.size() && (token[0] == "MODE" || token[0] == "mode"))
			Mode_cmd(cmd, fd);
		else if (token.size() && (token[0] == "PART" || token[0] == "part"))
			PART(cmd, fd);
		else if (token.size() && (token[0] == "PRIVMSG" || token[0] == "privmsg"))
			PRIVMSG(cmd, fd);
		else if (token.size() && (token[0] == "INVITE" || token[0] == "invite"))
			INVITE(cmd,fd);
		else if (token.size())
			_sendReponse(ERR_CMDNOTFOUND(GetClient(fd)->GetNickname(), token[0]), fd);
	}
	else if (!NotRegistered(fd))
		_sendReponse(ERR_NOTREGISTERED(std::string("*")), fd);
}

void Server::Client_authen(int fd, std::string cmd)
{
	Client *client = GetClient(fd);
	cmd = cmd.substr(4);
	size_t pos = cmd.find_first_not_of(" \t\v");
	if (pos != cmd.size())
	{
		cmd = cmd.substr(pos);
		if (cmd[0] == ':')
			cmd.erase(cmd.begin());
	}
	if (pos == std::string::npos || cmd.empty())
		_sendReponse(ERR_NOTENOUGHPARAM(std::string("*")), fd);
	else if (client->GetRegistered() == true)
	{
		std::string pass = cmd;
		if (pass == this->password)
			client->SetRegistered(true);
		else
			_sendReponse(ERR_INCORPASS(std::string("*")), fd);
	}
	else
		_sendReponse(ERR_ALREADYREGISTERED(GetClient(fd)->GetNickname()), fd);
}

void Server::Set_Username(std::string &username, int fd)
{
	std::vector<std::string> splited_cmd = Split_cmd(username);

	Client *client = GetClient(fd);
	if ((client == NULL) || splited_cmd.size() < 5)
	{
		_sendReponse(ERR_NOTENOUGHPARAM(client->GetNickname()), fd);
		return;
	}
	if (client == NULL || client->GetRegistered() == true)
	{
		_sendReponse(ERR_NOTREGISTERED(std::string("*")), fd);
		return;
	}
	else if (client != NULL && client->GetUsername().empty())
	{
		_sendReponse(ERR_ALREADYREGISTERED(client->GetNickname()), fd);
		return;
	}
	else
		client->SetUsername(splited_cmd[1]);
	if (client != NULL &&
		client->GetRegistered() == false &&
		client->GetUsername().empty() == false &&
		client->GetNickname().empty() == false &&
		client->GetNickname() != "*" &&
		client->GetLogedin() == false)
	{
		client->SetLogedin(true);
		_sendReponse(RPL_CONNECTED(client->GetNickname()), fd);
	}
}

void Server::Set_Nickname(std::string nickname, int fd)
{
	std::string insue;
	nickname = nickname.substr(4);
	size_t pos = nickname.find_first_not_of(" \t\v");
	if (pos < nickname.size())
	{
		nickname = nickname.substr(pos);
		if (nickname[0] == ':')
			nickname.erase(nickname.begin());
	}
	Client *client = GetClient(fd);
	if (pos == std::string::npos || nickname.empty())
	{
		_sendReponse(ERR_NOTENOUGHPARAM(std::string("*")), fd);
		return;
	}

}

bool Server::NickNameInUse(std::string &name)
{
	for (size_t i = 0; i < this->Clients.size(); i++)
	{
		if (this->Clients[i].GetNickname() == name)
			return true;
	}
	return false;
}

bool Server::IsNicknameValid(std::string &name)
{
	if (name.empty() == true || (name[0] == '&' || name[0] == '#' || name[0] == ':'))
		return false;
	for (size_t i = 0; i < name.size(); i++)
	{
		if (std::isalnum(name[i]) == false && name[i] != '_')
			return false;
	}
	return true;
}
