/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   engine_display.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rhiguita <rhiguita@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 13:20:00 by rhiguita          #+#    #+#             */
/*   Updated: 2026/12/18 13:20:00 by rhiguita         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/cub3D.h"

/* Ignore transient BadWindow errors while querying the focused X11 window. */
static int	ft_ignore_x_err(Display *dpy, XErrorEvent *ev)
{
	(void)dpy;
	(void)ev;
	return (0);
}

static int	ft_find_mon_at(XRRMonitorInfo *mons, int nmon, int x, int y)
{
	int	i;

	i = 0;
	while (i < nmon)
	{
		if (x >= mons[i].x && x < mons[i].x + mons[i].width
			&& y >= mons[i].y && y < mons[i].y + mons[i].height)
			return (i);
		i++;
	}
	return (-1);
}

/* Prefer the monitor hosting the focused window, else primary, else first. */
static int	ft_pick_monitor(Display *dpy, XRRMonitorInfo *mons, int nmon)
{
	Window				win[2];
	XWindowAttributes	attr;
	int					pos[2];
	int					i;
	XErrorHandler		prev;

	i = -1;
	prev = XSetErrorHandler(ft_ignore_x_err);
	XGetInputFocus(dpy, &win[0], &pos[0]);
	if (win[0] != None && win[0] != PointerRoot
		&& win[0] != DefaultRootWindow(dpy)
		&& XGetWindowAttributes(dpy, win[0], &attr)
		&& XTranslateCoordinates(dpy, win[0], DefaultRootWindow(dpy),
			attr.width / 2, attr.height / 2, &pos[0], &pos[1], &win[1]))
		i = ft_find_mon_at(mons, nmon, pos[0], pos[1]);
	XSetErrorHandler(prev);
	if (i >= 0)
		return (i);
	while (++i < nmon)
		if (mons[i].primary)
			return (i);
	return (0);
}

void	ft_detect_monitor(t_grl *grl)
{
	Display			*dpy;
	XRRMonitorInfo	*mons;
	int				nmon;
	int				idx;

	dpy = *(Display **)grl->engine.mlx;
	mons = XRRGetMonitors(dpy, DefaultRootWindow(dpy), True, &nmon);
	if (!mons || nmon <= 0)
	{
		if (mons)
			XRRFreeMonitors(mons);
		mlx_get_screen_size(grl->engine.mlx, &grl->engine.win_w,
			&grl->engine.win_h);
		return ;
	}
	idx = ft_pick_monitor(dpy, mons, nmon);
	grl->engine.win_x = mons[idx].x;
	grl->engine.win_y = mons[idx].y;
	grl->engine.win_w = mons[idx].width;
	grl->engine.win_h = mons[idx].height;
	if (nmon > 1)
		printf("ENGINE: %d monitors detected, opening on monitor %d (%dx%d)\n",
			nmon, idx + 1, grl->engine.win_w, grl->engine.win_h);
	XRRFreeMonitors(mons);
}

void	ft_place_window(t_grl *grl)
{
	Display	*dpy;
	Window	win;

	dpy = *(Display **)grl->engine.mlx;
	win = *(Window *)grl->engine.win;
	XMoveWindow(dpy, win, grl->engine.win_x, grl->engine.win_y);
	XFlush(dpy);
}
