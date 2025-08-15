for f in /usr/share/arm-2009q1/bin/arm-none-linux-gnueabi-*; do 
    echo $f && BASE=`basename $f` && ln -s $f /usr/local/bin/${BASE/arm-linux/arm-none-linux}; 
done