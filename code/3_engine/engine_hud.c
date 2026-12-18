/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine_hud.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rhiguita <rhiguita@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 14:05:00 by rhiguita          #+#    #+#             */
/*   Updated: 2026/12/18 14:05:00 by rhiguita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3D.h"

static void	ft_hud_rect(t_grl *grl, int pos[2], int size[2], int color)
{
	int	x;
	int	y;

	y = 0;
	while (y < size[1])
	{
		x = 0;
		while (x < size[0])
		{
			ft_put_pixel(grl, pos[0] + x, pos[1] + y, color);
			x++;
		}
		y++;
	}
}

static void	ft_hud_draw_cells(t_grl *grl, int tile, int ox, int oy)
{
	int	r;
	int	c;
	int	p[2];
	int	s[2];

	s[0] = tile;
	s[1] = tile;
	r = -1;
	while (++r < grl->map_height)
	{
		c = -1;
		while (++c < grl->map_width)
		{
			p[0] = ox + c * tile;
			p[1] = oy + r * tile;
			if (grl->solid_map[r][c] == 1)
				ft_hud_rect(grl, p, s, 0x4A6FA5);
			else if (grl->map_block[r][c] != ' ')
				ft_hud_rect(grl, p, s, 0x162032);
		}
	}
}

static void	ft_hud_draw_player(t_grl *grl, int tile, int ox, int oy)
{
	int	p[2];
	int	s[2];
	int	i;

	s[0] = tile / 2 + 2;
	s[1] = tile / 2 + 2;
	p[0] = ox + (int)(grl->player.pos_x * tile) - s[0] / 2;
	p[1] = oy + (int)(grl->player.pos_y * tile) - s[1] / 2;
	ft_hud_rect(grl, p, s, 0xFFD32A);
	i = 0;
	while (++i <= tile + 4)
	{
		ft_put_pixel(grl, ox + (int)(grl->player.pos_x * tile
				+ grl->player.dir_x * i),
			oy + (int)(grl->player.pos_y * tile + grl->player.dir_y * i),
			0x00FFAA);
	}
}

static void	ft_hud_crosshair(t_grl *grl)
{
	int	cx;
	int	cy;
	int	i;

	cx = grl->engine.win_w / 2;
	cy = grl->engine.win_h / 2;
	i = 4;
	while (i <= 10)
	{
		ft_put_pixel(grl, cx + i, cy, 0x00E5FF);
		ft_put_pixel(grl, cx - i, cy, 0x00E5FF);
		ft_put_pixel(grl, cx, cy + i, 0x00E5FF);
		ft_put_pixel(grl, cx, cy - i, 0x00E5FF);
		i++;
	}
	ft_put_pixel(grl, cx, cy, 0xFFFFFF);
}

void	ft_render_hud(t_grl *grl)
{
	int	tile;
	int	p[2];
	int	s[2];

	tile = 8;
	while ((grl->map_width * tile > grl->engine.win_w / 4
			|| grl->map_height * tile > grl->engine.win_h / 4) && tile > 2)
		tile--;
	p[0] = 14;
	p[1] = 14;
	s[0] = grl->map_width * tile + 4;
	s[1] = grl->map_height * tile + 4;
	ft_hud_rect(grl, p, s, 0x00E5FF);
	p[0] = 16;
	p[1] = 16;
	s[0] = grl->map_width * tile;
	s[1] = grl->map_height * tile;
	ft_hud_rect(grl, p, s, 0x0B101B);
	ft_hud_draw_cells(grl, tile, 16, 16);
	ft_hud_draw_player(grl, tile, 16, 16);
	ft_hud_crosshair(grl);
}
