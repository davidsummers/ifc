Name: ifc
Version: @VERSION@
Release: @RELEASE@.@BUILD@%{?dist}
Vendor: David Summers
URL: https://github.com/dwsummers/ifc
License: Copyright (C) 1985 - 2019 All Church Technical Service
Summary: International Fixed Calendar
Source: ifc-%{version}.tar.gz
Group: Utilities/System
Packager: david@summersoft.fay.ar.us
BuildRequires: cmake3
ExcludeArch: noarch

%description
International Fixed Calendar

%changelog
* Fri Sep 26 2025 David Summers <david@summersoft.fay-ar.us> 1.0
- First version building now on EL9 in GITLAB.

%prep
%setup -q

%build
# Build the distribution.
mkdir -p ../build-ifc
cd ../build-ifc
if [ -f /usr/bin/cmake3 ]; then export CMAKE=cmake3; else export CMAKE=cmake; fi
$CMAKE -DIFC_VERSION=%{version} -DIFC_RELEASE=%{release} -DIFC_BUILD=@BUILD@ ../favor-%{version}
make -j `nproc`

%install
cd ../build-ifc
/bin/rm -rf $RPM_BUILD_ROOT
mkdir -p $RPM_BUILD_ROOT/usr/bin

# Install executable
cp ifc $RPM_BUILD_ROOT/usr/bin

%clean
rm -rf $RPM_BUILD_ROOT

%files
%defattr(-,root,root)
/usr/bin/*
