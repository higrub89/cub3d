/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine_render.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rhiguita <rhiguita@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/24 11:01:55 by rhiguita          #+#    #+#             */
/*   Updated: 2026/12/18 14:00:00 by rhiguita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3D.h"

void	ft_put_pixel(t_grl *grl, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= grl->engine.win_w || y < 0 || y >= grl->engine.win_h)
		return ;
	dst = grl->engine.screen_buff.addr + (y * grl->engine.screen_buff.line_len
			+ x * (grl->engine.screen_buff.bpp / 8));
	*(unsigned int *)dst = color;
}

static int	ft_blend_fog(int color, double factor)
{
	int	rgb[3];

	if (factor < 0.08)
		factor = 0.08;
	if (factor > 1.0)
		factor = 1.0;
	rgb[0] = (int)(((color >> 16) & 0xFF) * factor + 10.0 * (1.0 - factor));
	rgb[1] = (int)(((color >> 8) & 0xFF) * factor + 14.0 * (1.0 - factor));
	rgb[2] = (int)((color & 0xFF) * factor + 23.0 * (1.0 - factor));
	return ((rgb[0] << 16) | (rgb[1] << 8) | rgb[2]);
}

void	ft_render_floor_ceiling(t_grl *grl)
{
	int		*ptr;
	int		x;
	int		y;
	int		color;
	double	horizon;

	y = -1;
	while (++y < grl->engine.win_h)
	{
		ptr = (int *)(grl->engine.screen_buff.addr
				+ (y * grl->engine.screen_buff.line_len));
		horizon = fabs((double)y - (double)(grl->engine.win_h / 2))
			/ (double)(grl->engine.win_h / 2);
		color = ft_blend_fog(
				grl->assets.colors_rgb[y < grl->engine.win_h / 2],
				0.20 + 0.80 * horizon);
		x = -1;
		while (++x < grl->engine.win_w)
		{
			*ptr = color;
			ptr++;
		}
	}
}

static void	ft_draw_texture_stripe(t_grl *grl, t_ray *ray, int x)
{
	t_img	*tex;
	int		y;
	int		tex_y;
	double	factor;
	char	*src;

	tex = &grl->engine.textures[(ray->side == 0) * (2 + (ray->ray_dir_x > 0))
		+ (ray->side == 1) * (ray->ray_dir_y > 0)];
	factor = 1.0 / (1.0 + ray->perp_wall_dist * ray->perp_wall_dist * 0.035);
	if (ray->side == 1)
		factor *= 0.78;
	ray->step = 1.0 * tex->height / ray->line_height;
	ray->tex_pos = (ray->draw_start - grl->engine.win_h / 2
			+ ray->line_height / 2) * ray->step;
	y = ray->draw_start;
	while (y <= ray->draw_end)
	{
		tex_y = ((int)ray->tex_pos) % tex->height;
		if (tex_y < 0)
			tex_y = 0;
		ray->tex_pos += ray->step;
		src = tex->addr + (tex_y * tex->line_len + ray->tex_x * (tex->bpp / 8));
		ft_put_pixel(grl, x, y, ft_blend_fog(*(unsigned int *)src, factor));
		y++;
	}
}

void	ft_raycast_walls(t_grl *grl)
{
	t_ray	ray;
	int		x;

	x = 0;
	while (x < grl->engine.win_w)
	{
		ft_init_ray(&ray, grl, x);
		ft_calc_step(&ray, grl);
		ft_perform_dda(&ray, grl);
		ft_calc_wall_height(&ray, grl);
		ft_calc_texture_x(&ray, grl);
		ft_draw_texture_stripe(grl, &ray, x);
		x++;
	}
}
