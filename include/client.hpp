/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agleizes <agleizes@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/17 16:52:25 by agleizes          #+#    #+#             */
/*   Updated: 2026/02/17 16:57:41 by agleizes         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP
# define CLIENT_HPP

# include "irc.hpp"

class Client
{
	private:
		int			fd;
		std::string ip;

	public:
		Client(){};
		int getFd() const { return fd; }

		void setFd(int fd) { this->fd = fd; }
		void setIp(std::string ipadd) { ip = ipadd; }
};

#endif
