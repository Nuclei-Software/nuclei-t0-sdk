MIDDLEWARE_LWIP := $(NUCLEI_SDK_MIDDLEWARE)/LWIP

INCDIRS +=$(MIDDLEWARE_LWIP)/src/include/ipv4 \
        $(MIDDLEWARE_LWIP)/src/include/netif \
        $(MIDDLEWARE_LWIP)/src/include/posix \
        $(MIDDLEWARE_LWIP)/src/include/posix/sys \
        $(MIDDLEWARE_LWIP)/src/include/lwip \
        $(MIDDLEWARE_LWIP)/src/include \
        $(MIDDLEWARE_LWIP)/src/include/apps/lwiperf 

C_SRCDIRS += $(MIDDLEWARE_LWIP)          \
        $(MIDDLEWARE_LWIP)/src/api              \
        $(MIDDLEWARE_LWIP)/src/core             \
        $(MIDDLEWARE_LWIP)/src/core/ipv4        \
        $(MIDDLEWARE_LWIP)/src/core/ipv6        \
        $(MIDDLEWARE_LWIP)/src/netif            \
        $(MIDDLEWARE_LWIP)/src/netif/ppp        \
        $(MIDDLEWARE_LWIP)/src/apps/lwiperf      \
                $(MIDDLEWARE_LWIP)/src/apps/lwiperf 

