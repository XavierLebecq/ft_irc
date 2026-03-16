/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_mode.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/15 15:30:05 by agleizes          #+#    #+#             */
/*   Updated: 2026/03/15 17:13:39 by agleizes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "irc.hpp"

std::string Server::Mode_To_Append(std::string chain, char opera, char mode)
{
	std::stringstream ss;

	ss.clear();
	char last = '\0';

	for (size_t i = 0; i < chain.size(); i++)
	{
		if (chain[i] == '+' || chain[i] == '-')
			last = chain[i];
	}
	if (last != opera)
		ss << opera << mode;
	else
		ss << mode;
	return ss.str();
}

void Server::Get_Cmd_Args(std::string cmd, std::string &name, std::string &modeset, std::string &params)
{
	std::istringstream stm(cmd);

	stm >> name;
	stm >> modeset;

	size_t found = cmd.find_last_not_of(name + modeset + "\t\v");
	if (found != std::string::npos)
		params = cmd.substr(found);
}

std::vector<std::string> Server::SplitParams(std::string params)
{
	if (!params.empty() && params[0] == '0')
		params.erase(params.begin());
	std::vector<std::string> tokens;
	std::string param;
	std::istringstream stm(params);
	while (std::getline(stm, param, ','))
	{
		tokens.push_back(param);
		param.clear();
	}
	return tokens;
}

void Server::Mode_cmd(std::string &cmd, int fd)
{
	std::string channelName;
	std::string params;
	std::string modeset;
	std::stringstream mode_chain;
	std::string arguments = ":";
	Channel *channel;
	char opera = '\0';

	arguments.clear();
	mode_chain.clear();
	Client *cli = GetClient(fd);
	size_t found = cmd.find_last_not_of("MODEmode \t\v");
	if (found != std::string::npos)
		cmd = cmd.substr(found);
	else
	{
		_sendResponse(ERR_NOTENOUGHPARAM(cli->GetNickname()), fd);
		return ;
	}
	Get_Cmd_Args(cmd ,channelName, modeset ,params);
	std::vector<std::string> tokens = SplitParams(params);
	if(channelName[0] != '#' || !(channel = GetChannel(channelName.substr(1))))
	{
		_sendResponse(ERR_CHANNELNOTFOUND(cli->GetUsername(),channelName), fd);
		return ;
	}
	else if (!channel->GetClient(fd) && !channel->GetAdmin(fd))
	{
		SendError(442, GetClient(fd)->GetNickname(), channelName, GetClient(fd)->GetFd(), " :You're not on that channel\r\n");
		return;
	}
	else if (modeset.empty()) // response with the channel modes (MODE #channel)
	{
		_sendResponse(RPL_CHANNELMODES(cli->GetNickname(), channel->GetName(), channel->GetModes()) + \
		RPL_CREATIONTIME(cli->GetNickname(), channel->GetName(), channel->GetCreatedAt()),fd);
		return ;
	}
	else if (!channel->GetAdmin(fd)) // client is not channel operator
	{
		_sendResponse(ERR_NOTOPERATOR(channel->GetName()), fd);
		return ;
	}
	else if(channel)
	{
		size_t pos = 0;
		for(size_t i = 0; i < modeset.size(); i++)
		{
			if(modeset[i] == '+' || modeset[i] == '-')
				opera = modeset[i];
			else
			{
				if(modeset[i] == 'i')//invite mode
					mode_chain << Invite_only(channel , opera, mode_chain.str());
				else if (modeset[i] == 't') //topic restriction mode
					mode_chain << Topic_restricted(channel, opera, mode_chain.str());
				else if (modeset[i] == 'k') //password set/remove
					mode_chain <<  Password_mode(tokens, channel, pos, opera, fd, mode_chain.str(), arguments);
				else if (modeset[i] == 'o') //set/remove user operator privilege
						mode_chain << Operator_privilege(tokens, channel, pos, fd, opera, mode_chain.str(), arguments);
				else if (modeset[i] == 'l') //set/remove channel limits
					mode_chain << Channel_limit(tokens, channel, pos, opera, fd, mode_chain.str(), arguments);
				else
					_sendResponse(ERR_UNKNOWNMODE(cli->GetNickname(), channel->GetName(),modeset[i]),fd);
			}
		}
	}
	std::string chain = mode_chain.str();
	if(chain.empty())
		return ;
 	channel->SendToAllClients(RPL_CHANGEMODE(cli->GetHostName(), channel->GetName(), mode_chain.str(), arguments));
}

std::string Server::Invite_only(Channel *channel, char opera, std::string chain)
{
	std::string param;
	param.clear();
	if(opera == '+' && !channel->GetModeValueAtIndex(0))
	{
		channel->SetModesAtindex(0, true);
		channel->SetInviteOnly(1);
		param =  Mode_To_Append(chain, opera, 'i');
	}
	else if (opera == '-' && channel->GetModeValueAtIndex(0))
	{
		channel->SetModesAtindex(0, false);
		channel->SetInviteOnly(0);
		param =  Mode_To_Append(chain, opera, 'i');
	}
	return param;
}

std::string Server::Topic_restricted(Channel *channel ,char opera, std::string chain)
{
	std::string param;
	param.clear();
	if(opera == '+' && !channel->GetModeValueAtIndex(1))
	{
		channel->SetModesAtindex(1, true);
		channel->SetTopicRestricted(true);
		param =  Mode_To_Append(chain, opera, 't');
	}
	else if (opera == '-' && channel->GetModeValueAtIndex(1))
	{
		channel->SetModesAtindex(1, false);
		channel->SetTopicRestricted(false);
		param =  Mode_To_Append(chain, opera, 't');
	}
	return param;
}

bool validPassword(std::string password)
{
	if(password.empty())
		return false;
	for(size_t i = 0; i < password.size(); i++)
	{
		if(!std::isalnum(password[i]) && password[i] != '_')
			return false;
	}
	return true;
}
std::string Server::Password_mode(std::vector<std::string> tokens, Channel *channel, size_t &pos, char opera, int fd, std::string chain, std::string &arguments)
{
	std::string param;
	std::string pass;

	param.clear();
	pass.clear();
	if(tokens.size() > pos)
		pass = tokens[pos++];
	else
	{
		_sendResponse(ERR_NEEDMODEPARAM(channel->GetName(),std::string("(k)")),fd);
		return param;
	}
	if(!validPassword(pass))
	{
		_sendResponse(ERR_INVALIDMODEPARAM(channel->GetName(),std::string("(k)")),fd);
		return param;
	}
	if(opera == '+')
	{
		channel->SetModesAtindex(2, true);
		channel->SetPassword(pass);
		if(!arguments.empty())
			arguments += " ";
		arguments += pass;
		param = Mode_To_Append(chain,opera, 'k');
	}
	else if (opera == '-' && channel->GetModeValueAtIndex(2))
	{
		if(pass == channel->GetPassword())
		{
			channel->SetModesAtindex(2, false);
			channel->SetPassword("");
			param = Mode_To_Append(chain,opera, 'k');
		}
		else
			_sendResponse(ERR_KEYSET(channel->GetName()),fd);
	}
	return param;
}

std::string Server::Operator_privilege(std::vector<std::string> tokens, Channel *channel, size_t& pos, int fd, char opera, std::string chain, std::string& arguments)
{
	std::string user;
	std::string param;

	param.clear();
	user.clear();
	if(tokens.size() > pos)
		user = tokens[pos++];
	else
	{
		_sendResponse(ERR_NEEDMODEPARAM(channel->GetName(),"(o)"),fd);
		return param;
	}
	if(!channel->ClientInChannel(user))
	{
		_sendResponse(ERR_NOSUCHNICK(channel->GetName(), user),fd);
		return param;
	}
	if(opera == '+')
	{
		channel->SetModesAtindex(3,true);
		if(channel->Change_ClientToAdmin(user))
		{
			param = Mode_To_Append(chain, opera, 'o');
			if(!arguments.empty())
				arguments += " ";
			arguments += user;
		}
	}
	else if (opera == '-')
	{
		channel->SetModesAtindex(3,false);
		if(channel->Change_AdminToClient(user))
		{
			param = Mode_To_Append(chain, opera, 'o');
				if(!arguments.empty())
					arguments += " ";
			arguments += user;

		}
	}
	return param;
}

bool Server::Is_Valid_Limit(std::string& limit)
{
	return (!(limit.find_first_not_of("0123456789")!= std::string::npos) && std::atoi(limit.c_str()) > 0);
}

std::string Server::Channel_limit(std::vector<std::string> tokens,  Channel *channel, size_t &pos, char opera, int fd, std::string chain, std::string& arguments)
{
	std::string limit;
	std::string param;

	param.clear();
	limit.clear();
	if(opera == '+')
	{
		if(tokens.size() > pos )
		{
			limit = tokens[pos++];
			if(!Is_Valid_Limit(limit))
			{
				_sendResponse(ERR_INVALIDMODEPARAM(channel->GetName(),"(l)"), fd);
			}
			else
			{
				channel->SetModesAtindex(4, true);
				channel->SetLimit(std::atoi(limit.c_str()));
				if(!arguments.empty())
					arguments += " ";
				arguments += limit;
				param =  Mode_To_Append(chain, opera, 'l');
			}
		}
		else
			_sendResponse(ERR_NEEDMODEPARAM(channel->GetName(),"(l)"),fd);
	}
	else if (opera == '-' && channel->GetModeValueAtIndex(4))
	{
		channel->SetModesAtindex(4, false);
		channel->SetLimit(0);
		param  = Mode_To_Append(chain, opera, 'l');
	}
	return param;
}
