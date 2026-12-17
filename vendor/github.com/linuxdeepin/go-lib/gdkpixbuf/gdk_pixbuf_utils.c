// SPDX-FileCopyrightText: 2018 - 2022 UnionTech Software Technology Co., Ltd.
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include <stdio.h>
#include <glib.h>
#include <gdk/gdk.h>
#include <gdk/gdkx.h>
#include <X11/Xlib.h>
#include <gdk-pixbuf/gdk-pixbuf.h>
#include "gdk_pixbuf_utils.h"

int init_gdk_xlib() {
        XInitThreads();         /* should be called before gdk_init() */
        return init_gdk();
}

int init_gdk() {
        return gdk_init_check(NULL, NULL);
}

const char *get_image_format(const char *img_file) {
        GdkPixbufFormat *format = gdk_pixbuf_get_file_info(img_file, NULL, NULL);
        if (format) {
                return (char *)gdk_pixbuf_format_get_name(format);
        }
        return NULL;
}

int get_image_size(const char *img_file, int *width, int *height) {
        GdkPixbufFormat *format = gdk_pixbuf_get_file_info(img_file, width, height);
        if (format) {
                return TRUE;
        }
        return FALSE;
}

int get_dominant_color(const GdkPixbuf *pixbuf, double *r, double *g, double *b) {
        if (pixbuf == NULL) {
                g_warning("pixbuf is NULL\n");
                return FALSE;
        }
        guint length = 0;
        guchar *pixels = gdk_pixbuf_get_pixels_with_length(pixbuf, &length);
        if (length == 0) {
                g_warning("zero length of pixbuf\n");
                return FALSE;
        }

        // calculate dominant color of pixbuf
        long long sum_r = 0;
        long long sum_g = 0;
        long long sum_b = 0;
        long count = 0;
        int skip = gdk_pixbuf_get_n_channels(pixbuf);
        guint i = 0;
        for (i=0; i<length; i += skip) {
                if (skip == 4 && pixels[i+3] < 125) {
                        continue;
                }
                sum_r += pixels[i];
                sum_g += pixels[i+1];
                sum_b += pixels[i+2];
                count++;
        }
        if (count == 0) {
                g_warning("count is zero when calculating dominant color of pixbuf\n");
                return FALSE;
        }
        *r = sum_r / count;
        *g = sum_g / count;
        *b = sum_b / count;
        return TRUE;
}

int save(GdkPixbuf *pixbuf, const char *dest_file, const char *format) {
        GError *err = NULL;
        gdk_pixbuf_save (pixbuf, dest_file, format, &err, NULL);
        if (err) {
                g_debug("save gdk pixbuf to file failed: %s", err->message);
                g_error_free(err);
                return FALSE;
        }
        return TRUE;
}

GdkPixbuf *new_pixbuf_from_file(const char *img_file) {
        GError *err = NULL;
        GdkPixbuf *pixbuf = gdk_pixbuf_new_from_file(img_file, &err);
        if (err) {
                g_debug("new gdk pixbuf from file failed: %s", err->message);
                g_error_free(err);
                return NULL;
        }
        return pixbuf;
}

static unsigned long pack_pixel(Visual *visual, guchar r, guchar g, guchar b)
{
        unsigned long pixel = 0;
        unsigned int shift;

        shift = 0;
        while (!((visual->red_mask >> shift) & 1))
                shift++;
        pixel |= ((unsigned long) r << shift) & visual->red_mask;

        shift = 0;
        while (!((visual->green_mask >> shift) & 1))
                shift++;
        pixel |= ((unsigned long) g << shift) & visual->green_mask;

        shift = 0;
        while (!((visual->blue_mask >> shift) & 1))
                shift++;
        pixel |= ((unsigned long) b << shift) & visual->blue_mask;

        return pixel;
}

/* gdk-pixbuf-xlib was removed from modern gdk-pixbuf.  DDE only needs the
 * pixbuf APIs, but keep these two helpers working with plain Xlib so the
 * exported Go API does not silently disappear. */
Pixmap convert_pixbuf_to_xpixmap(GdkPixbuf *pixbuf) {
        Display *dpy = GDK_DISPLAY_XDISPLAY(gdk_display_get_default());
        if (!dpy || !pixbuf)
                return 0;

        int width = gdk_pixbuf_get_width(pixbuf);
        int height = gdk_pixbuf_get_height(pixbuf);
        int n_channels = gdk_pixbuf_get_n_channels(pixbuf);
        int rowstride = gdk_pixbuf_get_rowstride(pixbuf);
        guchar *pixels = gdk_pixbuf_get_pixels(pixbuf);
        Visual *visual = DefaultVisual(dpy, DefaultScreen(dpy));
        int depth = DefaultDepth(dpy, DefaultScreen(dpy));
        Pixmap xpixmap = XCreatePixmap(dpy, DefaultRootWindow(dpy), width, height, depth);
        XImage *image = XCreateImage(dpy, visual, depth, ZPixmap, 0, NULL,
                                     width, height, 32, 0);
        if (!image) {
                XFreePixmap(dpy, xpixmap);
                return 0;
        }
        image->data = calloc(image->bytes_per_line, height);
        if (!image->data) {
                XDestroyImage(image);
                XFreePixmap(dpy, xpixmap);
                return 0;
        }

        for (int y = 0; y < height; y++) {
                guchar *row = pixels + y * rowstride;
                for (int x = 0; x < width; x++) {
                        guchar *p = row + x * n_channels;
                        XPutPixel(image, x, y, pack_pixel(visual, p[0], p[1], p[2]));
                }
        }

        GC gc = XCreateGC(dpy, xpixmap, 0, NULL);
        XPutImage(dpy, xpixmap, gc, image, 0, 0, 0, 0, width, height);
        XFreeGC(dpy, gc);
        XDestroyImage(image);
        return xpixmap;
}

GdkPixbuf *convert_xpixmap_to_pixbuf(const Pixmap xpixmap, int width, int height) {
        Display *dpy = GDK_DISPLAY_XDISPLAY(gdk_display_get_default());
        if (!dpy || !xpixmap)
                return NULL;

        XImage *image = XGetImage(dpy, xpixmap, 0, 0, width, height, AllPlanes, ZPixmap);
        if (!image)
                return NULL;

        Visual *visual = DefaultVisual(dpy, DefaultScreen(dpy));
        GdkPixbuf *pixbuf = gdk_pixbuf_new(GDK_COLORSPACE_RGB, FALSE, 8, width, height);
        if (!pixbuf) {
                XDestroyImage(image);
                return NULL;
        }

        int rowstride = gdk_pixbuf_get_rowstride(pixbuf);
        guchar *pixels = gdk_pixbuf_get_pixels(pixbuf);
        for (int y = 0; y < height; y++) {
                guchar *row = pixels + y * rowstride;
                for (int x = 0; x < width; x++) {
                        unsigned long pixel = XGetPixel(image, x, y);
                        guchar *p = row + x * 3;
                        p[0] = (pixel & visual->red_mask) >> 16;
                        p[1] = (pixel & visual->green_mask) >> 8;
                        p[2] = pixel & visual->blue_mask;
                }
        }

        XDestroyImage(image);
        return pixbuf;
}

GdkPixbuf *copy_area_simple(const GdkPixbuf *src_pixbuf, int src_x, int src_y, int width, int height) {
        GdkPixbuf *dest_pixbuf = gdk_pixbuf_new(GDK_COLORSPACE_RGB, gdk_pixbuf_get_has_alpha(src_pixbuf),
                                                8, width, height);
        gdk_pixbuf_copy_area(src_pixbuf, src_x, src_y, width, height,
                             dest_pixbuf, 0, 0);
        return dest_pixbuf;
}

GdkPixbuf *screenshot() {
        GdkWindow *root;
        GdkPixbuf *pixbuf;
        root = gdk_get_default_root_window();
        int width = gdk_window_get_width(root);
        int height = gdk_window_get_height(root);
        pixbuf = gdk_pixbuf_get_from_window(root, 0, 0, width, height);
        return pixbuf;
}
