/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: xlebecq <xlebecq@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/03 00:13:27 by xlebecq           #+#    #+#             */
/*   Updated: 2026/03/03 11:31:25 by xlebecq          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <sys/socket.h>
#include <iostream>
#include <cerrno>
#include <cstring>

int	main(void)
{
	int ret;

	ret = 0;
	ret = socket(0, 0, 0);
	std::cout << ret << std::endl;
	if (ret == -1)
	{
		std::cout << std::strerror(errno) << std::endl;
		return (1);
	}
	return (0);
}
