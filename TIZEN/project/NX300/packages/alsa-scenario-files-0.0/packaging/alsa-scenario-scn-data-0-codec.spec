Name:       alsa-scenario-scn-data-0-codec 
Summary:    alsa-scenario-scn-data-0
Version:    0.0.44
Release:    1
Group:      TO_BE/FILLED_IN
License:    LGPLv2.1
BuildArch:  noarch
Source0:    %{name}-%{version}.tar.gz


%description
Description: alsa-scenario-scn-data-0


%package -n alsa-scenario-scn-data-0-base
Summary:    Base alsa scenario data
Group:      TO_BE/FILLED_IN

%description -n alsa-scenario-scn-data-0-base
alsa-scenario-scn-data-0


%package -n alsa-scenario-scn-data-0-wm8994
Summary:    Alsa scenario data for WM8994 codec
Group:      TO_BE/FILLED_IN

%description -n alsa-scenario-scn-data-0-wm8994
Alsa scenario data for Wolfson WM8994 codec


%package -n alsa-scenario-scn-data-0-mc1n2
Summary:    Alsa scenario data for MC1N2 codec
Group:      TO_BE/FILLED_IN

%description -n alsa-scenario-scn-data-0-mc1n2
Alsa scenario data for Yamaha MC1N2 codec


%package -n alsa-scenario-scn-data-0-levante
Summary:    Alsa scenario data for levente codec
Group:      TO_BE/FILLED_IN

%description -n alsa-scenario-scn-data-0-levante
Alsa scenario data for Marvell Levante codec


%package -n alsa-scenario-scn-data-0-twl6040
Summary:    Alsa scenario data for TWL6040 codec
Group:      TO_BE/FILLED_IN

%description -n alsa-scenario-scn-data-0-twl6040
Alsa scenario data for TI TWL6040 codec


%package -n alsa-scenario-scn-data-0-brcm
Summary:    Alsa scenario data for BRCM21553 chipset
Group:      TO_BE/FILLED_IN

%description -n alsa-scenario-scn-data-0-brcm
Alsa scenario data for BRCM21553 chipset


%package -n alsa-scenario-scn-data-0-wm1811
Summary:    Alsa scenario data for WM1811 codec
Group:      TO_BE/FILLED_IN

%description -n alsa-scenario-scn-data-0-wm1811
Alsa scenario data for Wolfson WM1811 codec


%package -n alsa-scenario-scn-data-0-msm
Summary:    Alsa scenario data for MSM8255 chipset
Group:      TO_BE/FILLED_IN

%description -n alsa-scenario-scn-data-0-msm
Alsa scenario data for Qualcomm MSM8255 chipset


%package -n alsa-scenario-scn-data-0-msm7x27
Summary:    Alsa scenario data for Qualcomm MSM7x27 chipset
Group:      TO_BE/FILLED_IN

%description -n alsa-scenario-scn-data-0-msm7x27
Alsa scenario data for Qualcomm MSM7x27 chipset


%prep
%setup -q 

./autogen.sh
%configure --disable-static 

%build

make %{?jobs:-j%jobs}

%install
rm -rf %{buildroot}
%make_install

%post -n alsa-scenario-scn-data-0-base
BASE_PATH=/usr/etc/sound
CODEC=default

chmod 644 $BASE_PATH/$CODEC/*
chmod 644 $BASE_PATH/$CODEC.conf

chown -R 0:6822 $BASE_PATH/$CODEC
chown 0:6822 $BASE_PATH/$CODEC.conf


%post -n alsa-scenario-scn-data-0-wm8994
BASE_PATH=/usr/etc/sound
CODEC=wm8994

chmod 644 $BASE_PATH/$CODEC/*
chmod 644 $BASE_PATH/$CODEC.conf

chown -R 0:6822 $BASE_PATH/$CODEC
chown 0:6822 $BASE_PATH/$CODEC.conf

ln -s $BASE_PATH/$CODEC $BASE_PATH/default
ln -s $BASE_PATH/$CODEC.conf $BASE_PATH/default.conf


%post -n alsa-scenario-scn-data-0-mc1n2
BASE_PATH=/usr/etc/sound
CODEC=mc1n2

chmod 644 $BASE_PATH/$CODEC/*
chmod 644 $BASE_PATH/$CODEC.conf

chown -R 0:6822 $BASE_PATH/$CODEC
chown 0:6822 $BASE_PATH/$CODEC.conf

ln -s $BASE_PATH/$CODEC $BASE_PATH/default
ln -s $BASE_PATH/$CODEC.conf $BASE_PATH/default.conf


%post -n alsa-scenario-scn-data-0-levante
BASE_PATH=/usr/etc/sound
CODEC=levante

chmod 644 $BASE_PATH/$CODEC/*
chmod 644 $BASE_PATH/$CODEC.conf

chown -R 0:6822 $BASE_PATH/$CODEC
chown 0:6822 $BASE_PATH/$CODEC.conf

ln -s $BASE_PATH/$CODEC $BASE_PATH/default
ln -s $BASE_PATH/$CODEC.conf $BASE_PATH/default.conf



%post -n alsa-scenario-scn-data-0-twl6040
BASE_PATH=/usr/etc/sound
CODEC=twl6040

chmod 644 $BASE_PATH/$CODEC/*
chmod 644 $BASE_PATH/$CODEC.conf

chown -R 0:6822 $BASE_PATH/$CODEC
chown 0:6822 $BASE_PATH/$CODEC.conf

ln -s $BASE_PATH/$CODEC $BASE_PATH/default
ln -s $BASE_PATH/$CODEC.conf $BASE_PATH/default.conf



%post -n alsa-scenario-scn-data-0-brcm
BASE_PATH=/usr/etc/sound
CODEC=brcm

chmod 644 $BASE_PATH/$CODEC/*
chmod 644 $BASE_PATH/$CODEC.conf

chown -R 0:6822 $BASE_PATH/$CODEC
chown 0:6822 $BASE_PATH/$CODEC.conf

ln -s $BASE_PATH/$CODEC $BASE_PATH/default
ln -s $BASE_PATH/$CODEC.conf $BASE_PATH/default.conf



%post -n alsa-scenario-scn-data-0-wm1811
BASE_PATH=/usr/etc/sound
CODEC=wm1811

chmod 644 $BASE_PATH/$CODEC/*
chmod 644 $BASE_PATH/$CODEC.conf

chown -R 0:6822 $BASE_PATH/$CODEC
chown 0:6822 $BASE_PATH/$CODEC.conf

ln -s $BASE_PATH/$CODEC $BASE_PATH/default
ln -s $BASE_PATH/$CODEC.conf $BASE_PATH/default.conf


%post -n alsa-scenario-scn-data-0-msm
BASE_PATH=/usr/etc/sound
CODEC=msm

chmod 644 $BASE_PATH/$CODEC/*
chmod 644 $BASE_PATH/$CODEC.conf

chown -R 0:6822 $BASE_PATH/$CODEC
chown 0:6822 $BASE_PATH/$CODEC.conf

ln -s $BASE_PATH/$CODEC $BASE_PATH/default
ln -s $BASE_PATH/$CODEC.conf $BASE_PATH/default.conf



%post -n alsa-scenario-scn-data-0-msm7x27
BASE_PATH=/usr/etc/sound
CODEC=msm7x27

chmod 644 $BASE_PATH/$CODEC/*
chmod 644 $BASE_PATH/$CODEC.conf

chown -R 0:6822 $BASE_PATH/$CODEC
chown 0:6822 $BASE_PATH/$CODEC.conf

ln -s $BASE_PATH/$CODEC $BASE_PATH/default
ln -s $BASE_PATH/$CODEC.conf $BASE_PATH/default.conf



%files -n alsa-scenario-scn-data-0-base
%defattr(-,root,root,-)
/usr/etc/sound/default/*
/usr/etc/sound/default.conf

%files -n alsa-scenario-scn-data-0-wm8994
%defattr(-,root,root,-)
/usr/etc/sound/wm8994/*
/usr/etc/sound/wm8994.conf

%files -n alsa-scenario-scn-data-0-mc1n2
%defattr(-,root,root,-)
/usr/etc/sound/mc1n2/*
/usr/etc/sound/mc1n2.conf

%files -n alsa-scenario-scn-data-0-levante
%defattr(-,root,root,-)
/usr/etc/sound/levante/*
/usr/etc/sound/levante.conf

%files -n alsa-scenario-scn-data-0-twl6040
%defattr(-,root,root,-)
/usr/etc/sound/twl6040/*
/usr/etc/sound/twl6040.conf

%files -n alsa-scenario-scn-data-0-brcm
%defattr(-,root,root,-)
/usr/etc/sound/brcm/*
/usr/etc/sound/brcm.conf

%files -n alsa-scenario-scn-data-0-wm1811
%defattr(-,root,root,-)
/usr/etc/sound/wm1811/*
/usr/etc/sound/wm1811.conf

%files -n alsa-scenario-scn-data-0-msm
%defattr(-,root,root,-)
/usr/etc/sound/msm/*
/usr/etc/sound/msm.conf

%files -n alsa-scenario-scn-data-0-msm7x27
%defattr(-,root,root,-)
/usr/etc/sound/msm7x27/*
/usr/etc/sound/msm7x27.conf

