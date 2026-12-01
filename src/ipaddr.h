#pragma once

#include <inaddr.h>
#include <in6addr.h>

#define ST_MAX_SHARED_SUBNETS 32

typedef struct tag_ST_SHARED_SUBNET
{
	unsigned long Network;
	unsigned long PrefixLength;
} ST_SHARED_SUBNET;

typedef struct tag_ST_IP_ADDRESSES
{
	IN_ADDR TunnelIpv4;
	IN_ADDR InternetIpv4;

	IN6_ADDR TunnelIpv6;
	IN6_ADDR InternetIpv6;

	// Zero disarms the policy. Keep the LUID when an address is lost.
	unsigned __int64 TunnelLuid;
	unsigned long SharedSubnetCount;
	unsigned long Reserved;
	ST_SHARED_SUBNET SharedSubnets[ST_MAX_SHARED_SUBNETS];
}
ST_IP_ADDRESSES;

static_assert(sizeof(ST_IP_ADDRESSES) == 312, "Unexpected DEEPS KASKAD address request layout");

namespace ip
{

bool
ValidTunnelIpv4Address
(
	const ST_IP_ADDRESSES *IpAddresses
);

bool
ValidInternetIpv4Address
(
	const ST_IP_ADDRESSES *IpAddresses
);

bool
ValidTunnelIpv6Address
(
	const ST_IP_ADDRESSES *IpAddresses
);

bool
ValidInternetIpv6Address
(
	const ST_IP_ADDRESSES *IpAddresses
);

} // namespace ip
