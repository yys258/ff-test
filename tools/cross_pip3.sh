#!/bin/bash
####################
# usage cross_pip.sh  $(TARGET_DIR) $(SOURCE_TYPE) $(PKG_NAME/PKG_SOURCE) $(PKG_VERSION)
# $(SOURCE_TYPE) = install/build
# Example cross_pip.sh python_tmp/site-package install pyserial 3.5
#	  cross_pip.sh python_tmp/site-package build src/pyserial
set -ex
export LD_LIBRARY_PATH=$PWD/python/python_host/libssl
BUILD_PYTHON=$PWD/python/python_host/bin/python3
CROSS_PYTHON=$PWD/python_tmp/python3.8.4/usr/bin/python3.8
################################################################
# Set up crossenv
if [ "$2" = "init" ];then
$BUILD_PYTHON -m pip install crossenv
$BUILD_PYTHON -m crossenv $CROSS_PYTHON $PWD/python_venv --cc=$CC --cxx=$CXX

#cp $PWD/python/python_host/libssl/* /usr/lib/i386-linux-gnu/

. $PWD/python_venv/bin/activate
BUILD_SITE=$PWD/python_venv/build/lib/python3.x/site-packages
CROSS_SITE=$1

pip install wheel $PIPY_URL

exit 0
fi

################################################################
# Run crossenv
. $PWD/python_venv/bin/activate

BUILD_SITE=$PWD/python_venv/build/lib/python3.x/site-packages
CROSS_SITE=$1

export CFLAGS="${CFLAGS} -g -I$PWD/python/python3.8/Include"

if [ "$2" = "build" ];then
cd $3
cross-python setup.py bdist_wheel
cross-python setup.py install
else if [ x"$4" = x ]; then 
	pip install $3
else
	pip install $3==$4
fi
fi


	

