IFC_DIR = $(shell cd ../..; pwd)
BUILD_DIR = ${IFC_DIR}/build

IFC_BUILD = $(shell cd ${IFC_DIR}; git rev-parse --short=8 HEAD)

IFC_VERSION = $(shell grep "VERSION:" ${IFC_DIR}/.gitlab-ci.yml | tr -d '"' | sed -e 's/.*VERSION: //')
IFC_RELEASE = $(shell grep "RELEASE:" ${IFC_DIR}/.gitlab-ci.yml | tr -d '"' | sed -e 's/.*RELEASE: //')

all : macos

clean :
	rm -rf ${BUILD_DIR}

macos : 
	@echo IFC_DIR = ${IFC_DIR}
	@echo BUILD_DIR = ${BUILD_DIR}
	if [ ! -d ${BUILD_DIR} ]; then \
		mkdir -p ${BUILD_DIR}; \
		cd ${BUILD_DIR}; \
		cmake ${IFC_DIR}; \
	fi
	cd ${BUILD_DIR}; cmake --build .
	cd ${BUILD_DIR}; rm -rf *.dmg
	cd ${BUILD_DIR}; mkdir -p bin; cp ifc/ifc bin/
	cd ${BUILD_DIR}; ${IFC_DIR}/packages/macos/create-dmg \
	        --skip-jenkins \
		--volname "IFC ${IFC_VERSION}-${IFC_RELEASE}.${IFC_BUILD} Installer" \
		"ifc-${IFC_VERSION}-${IFC_RELEASE}.${IFC_BUILD}.dmg" \
		"bin"
