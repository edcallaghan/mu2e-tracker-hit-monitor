# Ed Callaghan
# Frontend for single-panel occupancy and charge timeseries
# July 2025

import argparse
from functools import partial
from matplotlib import animation
from matplotlib import pyplot as plt
from matplotlib.colors import LogNorm
from mpl_toolkits.axes_grid1 import make_axes_locatable
import numpy  as np
from datetime import datetime
from time import sleep
from TrackerMonitor import TrackerMonitor

def update(monitor, panelid, label, img):
    xx, yy = monitor.Snapshot(panelid, label)
    extent = None
    if 0 < len(xx):
        dx = xx[-1] - xx[0]
        dy = len(yy[0])
        extent = (-dx, 0, 0, +dy)
    try:
        #print(len(xx), len(yy))
        yy = np.array(yy).T
        img.set_data(yy)
        img.set_extent(extent)
        img.set_norm(None)
    except Exception as e:
        print('exception: %s' % str(e))
    return img

def init(img, monitor, panelid, label):
    img = update(monitor, panelid, label, img)
    return []

def animate(img, monitor, panelid, label, x):
    img = update(monitor, panelid, label, img)
    return []

def main(args):
    monitor = TrackerMonitor(14000, 1024, args.window, args.lifetime)
    monitor.Listen()

    panelid = args.panelid

    fig_counts = plt.figure()
    plt.xlabel('Time ago [s]')
    plt.ylabel('Channel #')
    counts = plt.imshow([[]], origin='lower')
    cbar = fig_counts.colorbar(counts)
    cbar.set_label('Occupancy [hits]', loc='center', rotation=270, labelpad=20.0)

    fig_charge = plt.figure()
    plt.xlabel('Time ago [s]')
    plt.ylabel('Channel #')
    charge = plt.imshow([[]], origin='lower')
    cbar = fig_charge.colorbar(charge)
    cbar.set_label('Summed amplitude [adc]', loc='center', rotation=270, labelpad=20.0)

    anim_counts = animation.FuncAnimation(fig_counts,
                    partial(animate, counts, monitor, panelid, 'count'),
                    frames=None,
                    init_func=partial(init, counts, monitor, panelid, 'count'),
                    interval=1000)
    anim_charge = animation.FuncAnimation(fig_charge,
                    partial(animate, charge, monitor, panelid, 'charge'),
                    frames=None,
                    init_func=partial(init, charge, monitor, panelid, 'charge'),
                    interval=1000)

    plt.show()

if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('-p', type=int, dest='panelid', required=True)
    parser.add_argument('-t', type=int, dest='lifetime', default=120)
    parser.add_argument('-w', type=int, dest='window', default=500)

    args = parser.parse_args()
    main(args)
