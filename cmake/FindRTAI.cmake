# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Author(s): Anton Deguet
# Created on: 2004-02-18
#
# Copyright (c) 2004-2009 Johns Hopkins University

# try to find RTAI on UNIX systems.
#
# The following values are defined
#
# RTAI_INCLUDE_DIR     - include directories to use RTAI
# RTAI_LIBRARIES       - link against this to use RTAI (fullpath)
#

IF (UNIX)
  SET(RTAI_SEARCH_PATH
    /usr
    /usr/local
    /usr/realtime
  )

  FIND_PATH(RTAI_DIR
            include/rtai.h ${RTAI_SEARCH_PATH})

  IF(RTAI_DIR) 
    SET(RTAI_INCLUDE_DIR ${RTAI_DIR}/include)
    FIND_LIBRARY(RTAI_LIBRARIES lxrt ${RTAI_DIR}/lib)
  ENDIF(RTAI_DIR)

ENDIF (UNIX)

