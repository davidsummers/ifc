##########################################################################
# Build an RPM from the current spec file and FAVOR directory tree.      #
#                                                                        #
# Note: The RPM and Makefile are set up to GENERATE RPMS as a non-root   #
# user in the user's home directory.  Of course to INSTALL the resulting #
# binary RPM the user has to log in as root.                             #
##########################################################################

TOP_DIR := $(shell pwd)/../..
VERSION_FILE := ${TOP_DIR}/.gitlab-ci.yml
SPEC_FILE := ./ifc.spec

RPMDIR := rpmbuild


NAME    := $(shell grep '^Name:'    < $(SPEC_FILE) | sed -e 's/^Name: //')
VERSION := $(shell grep 'VERSION:'  < $(VERSION_FILE) | sed -e 's/.*VERSION: //' | tr -d '"')
RELEASE := $(shell grep 'RELEASE:'  < $(VERSION_FILE) | sed -e 's/.*RELEASE: //' | tr -d '"')
BUILD   := $(shell git rev-parse --short=8 HEAD)

SOURCE_RPM_DIR := $(HOME)/$(RPMDIR)/SOURCES/

all : rpm

subversion rpm : check_release build_srpm_files build_rpm_files

check_release :
	@if [ "$(RELEASE)"x = "x" ]; \
	   then \
		echo "Please specifiy RELEASE"; \
		exit 1 \
	    else \
		exit 0; \
	fi
	@echo "Making $(NAME)-$(VERSION)-$(RELEASE).$(BUILD) (S)RPM..."

build_rpm_files : build_srpm_files
	cd $(SOURCE_RPM_DIR); rpmbuild -ba `basename $(SPEC_FILE)`

build_srpm_files : $(HOME)/.rpmmacros $(HOME)/$(RPMDIR) $(SPEC_FILE)
	@echo "*** Building SRPM files."
	rm -rf $(SOURCE_RPM_DIR)
	mkdir -p $(SOURCE_RPM_DIR)
	cd $(TOP_DIR); make clean
	sed -e 's/@VERSION@/$(VERSION)/g' -e 's/@RELEASE@/$(RELEASE)/g' -e 's/@BUILD@/$(BUILD)/g' < $(SPEC_FILE) > $(SOURCE_RPM_DIR)/$(SPEC_FILE)
	cd $(SOURCE_RPM_DIR); cp -r $(TOP_DIR) $(NAME)-$(VERSION); \
	   tar cfz $(NAME)-$(VERSION).tar.gz $(NAME)-$(VERSION) --exclude .svn --exclude .deps --exclude .libs; \
	   rm -rf $(NAME)-$(VERSION)

$(HOME)/.rpmmacros :
	@if [ ! -f $(HOME)/.rpmmacros ]; \
	   then \
	   echo "Creating $(HOME)/.rpmmacros"; \
	     rpmdev-setuptree; \
	   fi

$(HOME)/$(RPMDIR) :
	@echo "*** Testing for rpmbuild directory...."
