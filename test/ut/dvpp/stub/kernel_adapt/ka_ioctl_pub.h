/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2026. All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */

 #ifndef _KA_IOCTL_PUB_H
 #define _KA_IOCTL_PUB_H

#define _KA_IOC_NRBITS     8
#define _KA_IOC_TYPEBITS     8
#define _KA_IOC_SIZEBITS     13
#define _KA_IOC_DIRBITS     3

#define _KA_IOC_NRMASK     ((1 << _KA_IOC_NRBITS)-1)
#define _KA_IOC_TYPEMASK     ((1 << _KA_IOC_TYPEBITS)-1)
#define _KA_IOC_SIZEMASK     ((1 << _KA_IOC_SIZEBITS)-1)
#define _KA_IOC_DIRMASK     ((1 << _KA_IOC_DIRBITS)-1)

#define _KA_IOC_NRSHIFT     0
#define _KA_IOC_TYPESHIFT     (_KA_IOC_NRSHIFT+_KA_IOC_NRBITS)
#define _KA_IOC_SIZESHIFT     (_KA_IOC_TYPESHIFT+_KA_IOC_TYPEBITS)
#define _KA_IOC_DIRSHIFT     (_KA_IOC_SIZESHIFT+_KA_IOC_SIZEBITS)

/*
 * Direction bits _KA_IOC_NONE could be 0, but OSF/1 gives it a bit.
 * And this turns out useful to catch old ioctl numbers in header
 * files for us.
 */
#define _KA_IOC_NONE     1U
#define _KA_IOC_READ     2U
#define _KA_IOC_WRITE     4U

#define _KA_IOC(dir,type,nr,size)               \
     ((unsigned int)                    \
      (((dir)  << _KA_IOC_DIRSHIFT) |          \
       ((type) << _KA_IOC_TYPESHIFT) |          \
       ((nr)   << _KA_IOC_NRSHIFT) |          \
       ((size) << _KA_IOC_SIZESHIFT)))

/* used to create numbers */
#define _KA_IO(type,nr)          _KA_IOC(_KA_IOC_NONE,(type),(nr),0)
#define _KA_IOR(type,nr,size)     _KA_IOC(_KA_IOC_READ,(type),(nr),sizeof(size))
#define _KA_IOW(type,nr,size)     _KA_IOC(_KA_IOC_WRITE,(type),(nr),sizeof(size))
#define _KA_IOWR(type,nr,size)     _KA_IOC(_KA_IOC_READ|_KA_IOC_WRITE,(type),(nr),sizeof(size))

/* used to decode them.. */
#define _KA_IOC_DIR(nr)          (((nr) >> _KA_IOC_DIRSHIFT) & _KA_IOC_DIRMASK)
#define _KA_IOC_TYPE(nr)          (((nr) >> _KA_IOC_TYPESHIFT) & _KA_IOC_TYPEMASK)
#define _KA_IOC_NR(nr)          (((nr) >> _KA_IOC_NRSHIFT) & _KA_IOC_NRMASK)
#define _KA_IOC_SIZE(nr)          (((nr) >> _KA_IOC_SIZESHIFT) & _KA_IOC_SIZEMASK)

/* ...and for the drivers/sound files... */

#define KA_IOC_IN          (_KA_IOC_WRITE << _KA_IOC_DIRSHIFT)
#define KA_IOC_OUT          (_KA_IOC_READ << _KA_IOC_DIRSHIFT)
#define KA_IOC_INOUT     ((_KA_IOC_WRITE|_KA_IOC_READ) << _KA_IOC_DIRSHIFT)
#define KA_IOCSIZE_MASK     (_KA_IOC_SIZEMASK << _KA_IOC_SIZESHIFT)
#define KA_IOCSIZE_SHIFT     (_KA_IOC_SIZESHIFT)

 #endif