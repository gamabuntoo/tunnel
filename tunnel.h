/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tunnel.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gule-bat <gule-bat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/09 07:27:28 by gule-bat          #+#    #+#             */
/*   Updated: 2026/03/09 07:47:31 by gule-bat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TUNNEL_H
# define TUNNEL_H

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <math.h>
#include "mlx_linux/mlx.h"

#define X_AXIS	1000
#define Y_AXIS	1000

typedef struct s_sign
{
	void			*mlx;
	void			*win;
	struct s_data	*data;
}					t_mlx;


typedef struct s_data
{
	void		*img;
	void		*img2;
	char			*addr;
	char			*addr2;
	int				bits_per_pixel;
	int				line_length;
	int				endian;
	long double			zoom;
	long int			*x_pos;
	long int			*y_pos;
	long double			x;
	long double			y;
	long double			red;
	long double			green;
	long double			blue;
	int				iter;
	int				fract;
	unsigned int			color;
	char			colorpalette[256];
	char			screen[X_AXIS][Y_AXIS];
	char			preview[X_AXIS][Y_AXIS];
}					t_data;

#endif