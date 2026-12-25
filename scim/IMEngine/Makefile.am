## Makefile.am -- Process this file with automake to produce Makefile.in
## Copyright (C) 2002 James Su
##
## This program is free software; you can redistribute it and/or modify
## it under the terms of the GNU General Public License as published by
## the Free Software Foundation; either version 2, or (at your option)
## any later version.
##
## This program is distributed in the hope that it will be useful,
## but WITHOUT ANY WARRANTY; without even the implied warranty of
## MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
## GNU General Public License for more details.
##
## You should have received a copy of the GNU General Public License
## along with this program; if not, write to the Free Software
## Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.

MAINTAINERCLEANFILES    = Makefile.in
CLEANFILES              = *.bak

AM_CPPFLAGS             = -I$(top_srcdir)/src \
			  -DSCIM_CCIN_SERVER_MODULE_DATADIR=\"@SCIM_DATADIR@/ccinput\" \
			  -DSCIM_ICONDIR=\"@SCIM_ICONDIR@\" \
			  -DSCIM_CCINPUT_LOCALEDIR=\"$(localedir)\"

noinst_HEADERS          = scim_generic_table.h \
                          scim_ccin_imengine.h

noinst_LTLIBRARIES              = libgenerictable.la
libgenerictable_la_SOURCES      = scim_generic_table.cpp
libgenerictable_la_CXXFLAGS     = @SCIM_CFLAGS@

moduledir               = @SCIM_MODULEDIR@/IMEngine
module_LTLIBRARIES      = ccin.la

ccin_la_SOURCES        = scim_ccin_imengine.cpp
ccin_la_CXXFLAGS       = @SCIM_CFLAGS@

ccin_la_LDFLAGS        = -avoid-version -no-undefined \
                         -module \
                         @LIBTOOL_EXPORT_OPTIONS@

ccin_la_LIBADD         = libgenerictable.la \
                         $(top_builddir)/src/libccinput.la \
                         @SCIM_LIBS@ @LTLIBINTL@

# SCIM loads modules with dlopen(3); the libtool archives are not needed.
install-data-hook:
	rm -f $(DESTDIR)$(moduledir)/ccin.la

uninstall-hook:
	rm -f $(DESTDIR)$(moduledir)/ccin.so
