/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   testunel.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: gule-bat <gule-bat@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/02 15:41:42 by gule-bat          #+#    #+#             */
/*   Updated: 2026/03/09 07:48:17 by gule-bat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tunnel.h"

#define X_AXIS	1000
#define Y_AXIS	1000

int	ok = 0;
int	ok2 = 0;

void	my_mlx_pixel_put(t_data *data, int x, int y, int color)
{
	char	*dst;

	dst = data->addr + (y * data->line_length + x * (data->bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

void	renderer(long int x, long int y, t_mlx *mx, t_data *data)
{
	long long int	color;
	static long long int		phase = 360;
	static long long int		phase2 = 48;

	// if (phase < 512 && ok != 1)
	// 	phase+=1;
	// if (phase == 511)
	// {
	// 	ok = 1;
	// }
	// if (ok == 1)
	// {
	// 	if (phase >= 2)
	// 		phase-=1;
	// 	if (phase == 2)
	// 		ok = 2;
	// }
	if (phase < 5898240/4 && ok == 0)
	{
		phase *= 2;
		if (phase == 5898240/4)
			ok = 2;
	}
	if (ok == 2)
	{
		if (phase != 360)
			phase /= 2;
		if (phase == 360)
			ok = 0;
	}
	
	if (phase2 < 5898240/4 && ok2 == 0)
	{
		phase2 *= 2;
		if (phase2 == 5898240/4)
			ok2 = 2;
	}
	if (ok2 == 2)
	{
		if (phase2 != 48)
			phase2 /= 2;
		if (phase2 == 48)
			ok2 = 0;
	}
	if (phase == phase2 || (!phase || !phase2))
		exit(0);
	color = 0;
	x = 0;
	y = 0;


	while (y < Y_AXIS)
	{
		x = 0;
		color = 0;
		while (x < X_AXIS)
		{
			color = 1024*x*y;
			// color += (x+y * X_AXIS)*64;
			// if (phase % 2 == 0)
			// 	color = ((0xFF0000*128)+(phase))/2;
			// else if (phase % 3 == 1)
			// 	color = ((0xFFBB00*128)+(phase))/2;
			// else
			// 	color = ((0xFF2424*128)+(phase))/2;
			color += (int)(phase + (phase * sin(sqrt(((x - X_AXIS / 2.0 )*(x - X_AXIS / 2.0 )) + 
			(y - Y_AXIS / 2.0)*(y - Y_AXIS / 2.0)) / 64.0)));
			// // color = (int)(128.0 + (128.0 * sin(sqrt(((x - X_AXIS / 2.0 )*(x - X_AXIS / 2.0 )) + 
			// 		// (y - Y_AXIS / 2.0)*(y - Y_AXIS / 2.0)) / 8.0)));
			color += (int)(128.0 + (128.0 * sin(sqrt(((x - X_AXIS / 2.0 )*(x - X_AXIS / 2.0 )) + 
			(y - Y_AXIS / 2.0)*(y - Y_AXIS / 2.0)) / 8.0)));
			// // color /= 2.0;
			color -= (int)(
				phase / (
					sin(  sqrt(phase * ((x + X_AXIS / 2.0)*(x)) * X_AXIS / 2.0 )  )
						) + 
				phase / (
					sin (  sqrt(phase * ((y+ Y_AXIS / 2.0)*y) * Y_AXIS / 2.0)  )
				) / 8.0);
			// color -= (int)(phase + (phase * sin(sqrt(((x - X_AXIS / 2.0 )*(x - X_AXIS / 2.0 )) + 
			// (y - Y_AXIS / 2.0)*(y - Y_AXIS / 2.0)) * 8.0)));
			// color = 
			color /= sqrt((x - Y_AXIS / 2) * (x - Y_AXIS / 2) + (y - X_AXIS / 2) * (y - X_AXIS / 2)) *  128;
	// 		color /= (int)
    // (
    //     phase + (phase * sin(x / 16.0))
    //   + phase + (phase * sin(y / 32.0))
    //   + phase + (phase * sin(sqrt((double)((x - X_AXIS / 2.0)* (x - X_AXIS / 2.0) + (y - Y_AXIS / 2.0) * (y - Y_AXIS / 2.0))) / 16.0))
    //   + phase + (phase * sin(sqrt((double)(x * x + y * y)) / 8.0))
	// //   color /= (phase + (phase * sin(sqrt((x - Y_AXIS / 2.0) * (x - Y_AXIS / 2.0) + (y - X_AXIS / 2.0) * (y - X_AXIS / 2.0)) / 8.0)));
    // ) * phase2;
			color += (int)
    (
        phase + (phase * sin(x / 16.0))
      + phase + (phase * sin(y / 16.0))
    ) * phase2 * phase;
			color /= ((X_AXIS + X_AXIS) * (Y_AXIS + Y_AXIS) ) / phase2;
			// if (color < 255/2)
				// color *= 2;
			// else if ((float)(128.0 + (128.0 * sin(sqrt(((x - X_AXIS / 2.0 )*(x - X_AXIS / 2.0 )) + 
					// (y - Y_AXIS / 2.0)*(y - Y_AXIS / 2.0)) / 8.0))) < 0.01)
			color += sqrt((x*x)+(y*y) / 4) + (phase);
			color -= (phase + (phase * sin(sqrt((x - Y_AXIS / 2.0) * (x - Y_AXIS / 2.0) + (y - X_AXIS / 2.0) * (y - X_AXIS / 2.0)) * 2)));
			color += (phase + (phase * sin(sqrt((x - Y_AXIS / 2.0) * (x - Y_AXIS / 2.0) + (y - X_AXIS / 2.0) * (y - X_AXIS / 2.0)) * 2)));
			// color += (2/(phase2*phase))*(0.800);
			// color -= (int)(phase + (phase * sin(sqrt(((x - X_AXIS / 2.0 )*(x - X_AXIS / 2.0 )) + 
			// (y - Y_AXIS / 2.0)*(y - Y_AXIS / 2.0)) * 8.0)));
			color += (3.14159265*256);
			color = color/4;
			// else
			// {
				// my_mlx_pixel_put(data, x, y, (color));
				// x++;
				// break;
			// }
			if (color > 21456)
				color /= 2;
			// if (!color)
				// color = (phase2 + (phase2 * sin(sqrt((x - Y_AXIS / 2.0) * (x - Y_AXIS / 2.0) + (y - X_AXIS / 2.0) * (y - X_AXIS / 2.0)) * phase)));
			// printf("color = %lli", color);
			// if ((float)(128.0 + (128.0 * sin(sqrt(((x - X_AXIS / 2.0 )*(x - X_AXIS / 2.0 )) + 
					// (y - Y_AXIS / 2.0)*(y - Y_AXIS / 2.0)) / 8.0))) < 0.01)
				// my_mlx_pixel_put(data, x, y, (color>>1)*x/2);
			// else /*if (color > 255/2)*/
			if ((color % phase)%2)
			{
				color = color>>phase2*y;
				color += sqrt(phase * phase2)/sin(phase*phase2);
			}
			else
			{
				color = color>>phase*x;
				color += sqrt(x*y);
			}
			my_mlx_pixel_put(data, x, y, (color));
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(mx->mlx, mx->win, data->img, 0, 0);
	if ((phase >= 10244 && phase <= 2302908*2))
		usleep(11100);
	// else
		// usleep(111100);
	// mlx_destroy_display(mx->mlx);
	return ;
}

int	main(void)
{
	t_mlx		win;
	t_data	data;
	long int	x;
	long int	y;

	x = 0.0;
	y = 0.0;
	win.mlx = mlx_init();
	win.win = mlx_new_window(win.mlx, X_AXIS, Y_AXIS, "freq");
	data.img = mlx_new_image(win.mlx, X_AXIS, Y_AXIS);
	data.addr = mlx_get_data_addr(data.img, &data.bits_per_pixel, 
			&data.line_length, &data.endian);
	if (!win.win || !win.mlx)
		return (-1);
	// colorpal(data);
	while (1)
	{
		renderer(x, y, &win, &data);
		// usleep(1100);
	}
//	mlx_key_hook(
	mlx_loop(win.mlx);
}


// put args as values for AMPLIUTUDE, PERIOD, X SHIFT LEFT, Y SHIFT; ( argc != 5 return -1 )

		//	SEEDS	
			//- circle :
				// color = (int)(128.0 + (128.0 * sin(sqrt(((x - X_AXIS / 2.0 )*(x - X_AXIS / 2.0 )) + 
					// (y - Y_AXIS / 2.0)*(y - Y_AXIS / 2.0)) / 8.0)));
			//- first plasma = 
