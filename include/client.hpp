/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 16:52:25 by agleizes          #+#    #+#             */
/*   Updated: 2026/03/02 15:26:11 by agleizes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP
# define CLIENT_HPP

# include "irc.hpp"

class Client
{
	private:
		int							fd;
		bool						isOperator;
		bool						registered;
		std::string					nickname;
		bool						logedin;
		std::string 				username;
		std::string 				buffer;
		std::string 				ip;
		std::vector<std::string>	channels;

	public:
		Client();
		Client(std::string nickname, std::string username, int fd);
		Client(const Client &other);

		~Client();

		Client 		&operator=(const Client &other);

		// Getters
		int			GetFd();
		bool		GetRegistered();
		bool		GetInvited(std::string &channelName);
		std::string	GetNickname();
		bool		GetLogedin();
		std::string	GetUsername();
		std::string	GetIp();
		std::string	GetBuffer();
		std::string	GetHostName();

		// Setters
		void		SetFd(int fd);
		void		SetNickname(std::string &nickname);
		void		SetLogedin(bool value);
		void		setUsername(std::string &username);
		void		SetRegistered(bool registered);
		void		SetBuffer(std::string received);
		void		SetRegistered(bool value);
		void		SetIp(std::string ipadd);

		// Other methods
		void		ClearBuffer();
		void		AddChannelInvitation(std::string &channelName);
		void		RmvChannelInvitation(std::string &channelName);
};

#endif
