/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   channel.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 12:42:59 by agleizes          #+#    #+#             */
/*   Updated: 2026/03/16 18:08:35 by agleizes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHANNEL_HPP
# define CHANNEL_HPP

# include "irc.hpp"

class Client;
class Channel
{
	private:
		int									you_can_invite;
		int									topic;
		int									key;
		int									limit;
		bool								topic_restricted;
		std::string 						name;
		std::string							time_creation;
		std::string 						password;
		std::string 						created_at;
		std::string 						topic_content;
		std::vector<Client>					clients;
		std::vector<Client>					admins;
		std::vector<std::pair<char, bool> >	modes;

	public:
		Channel();
		Channel(Channel const &other);

		~Channel();

		Channel &operator=(Channel const &other);


		// Setters
		void		SetInviteOnly(int value);
		void		SetTopic(int topic);
		void		SetKey(int key);
		void		SetLimit(int limit);
		void		SetTopicContent(std::string topic_content);
		void		SetPassword(std::string password);
		void		SetName(std::string name);
		void		SetTime(std::string time);
		void		SetTopicRestricted(bool value);
		void		SetModesAtindex(size_t index, bool mode_value);
		void		SetCreatedAt(std::string created_at);
		void		Set_CreationTime();

		// Getters
		int			GetInviteOnly();
		int			GetTopic();
		int			GetKey();
		int			GetLimit();
		int			GetClientsNbr();
		bool		GetTopicRestricted();
		bool		GetModeValueAtIndex(size_t index);
		bool		ClientInChannel(std::string &nickname);
		std::string	GetTopicContent();
		std::string	GetPassword();
		std::string	GetName();
		std::string	GetTime();
		std::string	GetCreatedAt();
		std::string	GetModes();
		std::string	ClientList();
		Client		*GetClient(int fd);
		Client		*GetAdmin(int fd);
		Client		*GetClientInChannel(std::string nickname);

		// Other methods
		void		AddClient(Client newClient);
		void		AddAdmin(Client newAdmin);
		void		RemoveClient(int fd);
		void		RemoveAdmin(int fd);
		bool		Change_ClientToAdmin(std::string &nickname);
		bool		Change_AdminToClient(std::string &nickname);

		// Send message to all clients in channel
		void		SendToAllClients(std::string message);
		void		SendToAllClientsExceptOne(std::string message, int fd);
};

#endif
