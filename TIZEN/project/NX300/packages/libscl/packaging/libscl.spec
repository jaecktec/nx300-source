%define _optdir /opt
%define _appdir %{_optdir}/apps

Name:       libscl
Summary:    A library for developing XML-based software keyboards
Version:    0.1.0
Release:    1
Group:      TO BE / FILLED IN
License:    TO BE / FILLED IN
Source0:    libscl-%{version}.tar.gz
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
BuildRequires:  pkgconfig(libxml-2.0)


%description
A library that helps developing S/W Keyboard

%package devel
Summary:    SCL header file
Group:      Development/Libraries
Requires:   %{name} = %{version}-%{release}

%description devel
A devel pacakge of libscl library that helps developing S/W Keyboard

%prep
%setup -q


%build
cmake . -DCMAKE_INSTALL_PREFIX=%{_prefix}
make %{?jobs:-j%jobs}

%install
rm -rf %{buildroot}

%make_install



%post

%postun

%files
%defattr(-,root,root,-)
%{_libdir}/libscl.so
%{_datadir}/libscl/metadata.xml

%files devel
%defattr(-,root,root,-)
%{_includedir}/*
%{_libdir}/pkgconfig/libscl.pc
%{_bindir}/xml2binary
