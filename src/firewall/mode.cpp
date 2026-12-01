#include "mode.h"

namespace firewall
{

NTSTATUS
DetermineSplittingMode
(
	const ST_IP_ADDRESSES *IpAddresses,
	SPLITTING_MODE *Mode
)
{
	if (IpAddresses->TunnelLuid == 0)
	{
		return STATUS_INVALID_PARAMETER;
	}

	// Keep both families under policy when an interface loses its address.
	*Mode = SPLITTING_MODE::MODE_1;
	return STATUS_SUCCESS;
}

} // namespace firewall
