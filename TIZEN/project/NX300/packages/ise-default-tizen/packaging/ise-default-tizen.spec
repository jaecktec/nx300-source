Name:       ise-default-tizen
Summary:    Default keyboard ISE
Version:    1.1.0
Release:    1
Group:      TO BE / FILLED IN
License:    TO BE / FILLED IN
Source0:    ise-default-tizen-%{version}.tar.gz
Requires(post): /sbin/ldconfig
Requires(postun): /sbin/ldconfig
BuildRequires:  gettext-tools
BuildRequires:  cmake
BuildRequires:  pkgconfig(elementary)
BuildRequires:  pkgconfig(utilX)
BuildRequires:  pkgconfig(isf)
BuildRequires:  pkgconfig(vconf)
BuildRequires:  pkgconfig(aul)
BuildRequires:  pkgconfig(svi)
BuildRequires:  pkgconfig(sensor)
BuildRequires:  pkgconfig(dlog)
BuildRequires:  pkgconfig(x11)
BuildRequires:  pkgconfig(libscl)
BuildRequires:  pkgconfig(ecore-imf)



%description
Default input method



%prep
%setup -q


%build
CFLAGS="%{optflags} -DENABLE_RESOURCE_DATA_FILE" ; export CFLAGS
PREFIX="%{_prefix}" ; export PREFIX
./bootstrap
%configure --disable-static --prefix=%{_prefix}
make %{?jobs:-j%jobs}

%install
rm -rf %{buildroot}

%make_install

%post

%postun

%files 
%defattr(-,root,root,-)
%{_libdir}/scim-1.0/1.4.0/Helper/ise-default-tizen.so
%{_libdir}/scim-1.0/1.4.0/Helper/ise-default-tizen.help
%{_libdir}/scim-1.0/1.4.0/SetupUI/ise-default-tizen-setup.so
%{_datadir}/scim/icons/ise-default-tizen.png
%{_datadir}/isf/ise/ise-default-tizen/*
%{_datadir}/locale/*

