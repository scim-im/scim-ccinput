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

MAINTAINERCLEANFILES	= Makefile.in
CLEANFILES		= *.bak

AM_CPPFLAGS		= -DSCIM_CCINPUT_LOCALEDIR=\"$(localedir)\" \
			  -DSCIM_ICONDIR=\"@SCIM_ICONDIR@\"

if SCIM_BUILD_SETUP
SETUP_MODULE		= ccin-imengine-setup.la
endif

# Rules for setup module
setupmoduledir           = @SCIM_MODULEDIR@/SetupUI

setupmodule_LTLIBRARIES  = $(SETUP_MODULE)

ccin_imengine_setup_la_SOURCES = scim_ccin_imengine_setup.cpp

ccin_imengine_setup_la_CXXFLAGS = @SCIM_GTKUTILS_CFLAGS@ @SCIM_CFLAGS@

ccin_imengine_setup_la_LDFLAGS = -avoid-version \
				-module \
				@LIBTOOL_EXPORT_OPTIONS@

ccin_imengine_setup_la_LIBADD = @SCIM_GTKUTILS_LIBS@ @SCIM_LIBS@ @LTLIBINTL@

# SCIM loads modules with dlopen(3); the libtool archives are not needed.
install-data-hook:
	rm -f $(DESTDIR)$(setupmoduledir)/ccin-imengine-setup.la

uninstall-hook:
	rm -f $(DESTDIR)$(setupmoduledir)/ccin-imengine-setup.so
