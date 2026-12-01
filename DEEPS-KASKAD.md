# DEEPS KASKAD fork of the Mullvad split tunnel driver

This repository contains the source of the Windows kernel driver used by the
DEEPS KASKAD client for the experimental **Only selected apps use VPN**
routing mode. It is a modified copy of
[`mullvad/win-split-tunnel`](https://github.com/mullvad/win-split-tunnel).

- Upstream revision: `0a0eb97f67d1dbcb3d08bda66d3b24f465d95475`
  (version 1.3.0.0, the binary revision shipped with Mullvad VPN 2026.6).
- Upstream archive used to build this tree:
  `sha256 316d4854251e6aa1cfe3bf2300e9a8e4bb60b58a4702480eb37aea5fb1db31b2`.
- The two patches in `patches/` are exactly the changes applied on top of that
  archive. `patches/0001-deeps-kaskad-integration.patch` is the integration
  work, `patches/0002-shared-subnets.patch` adds the shared IPv4 subnet support
  used by panel-managed routes.

The tree in this repository is the upstream archive with both patches already
applied, so it can be built without patching. The upstream `README.md`,
`RELEASE.md`, `CHANGELOG.md`, `LICENSE-MPL.txt` and `LICENSE-GPL.md` are kept
unmodified and describe the original project and its release process.

## Local changes

- Separate device and service names: `\Device\DEEPSKASKADAPPVPN`,
  `\Global??\DEEPSKASKADAPPVPN`, `DEEPSKASKADAppVPN.sys`, service
  `DEEPSKASKADAppVPN`, INF hardware ID `Root\DEEPSKASKADAppVPN`.
- Own WFP sublayer and provider identifiers, so the driver coexists with other
  VPN clients instead of sharing Mullvad's filtering layers.
- VPN-only routing support: the driver accepts an address request that installs
  a high-metric default route and shared subnet routes, and blocks traffic that
  would otherwise leave the tunnel unclassified.
- Extended IPv4/IPv6 handling and process classification fixes required by the
  client's application list.
- Shared IPv4 subnets: routes that every application may reach through the
  tunnel while only the selected applications are routed into it.

The full diff against upstream is in `patches/`. `git log` and `CHANGELOG.md`
list the individual changes.

## Building

Building requires Windows with Visual Studio 2019 or later, the WDK and the
Windows SDK; see `README.md` and `RELEASE.md` for the upstream instructions.

The DEEPS KASKAD client builds the driver from this tree with:

```bat
build.bat <certificate-thumbprint>
```

The resulting image is named `DEEPSKASKADAppVPN.sys`.

## Signing

The driver is a kernel-mode driver, so Windows only loads it when it is signed
in a way the boot policy accepts.

- The binary bundled with the client's MSI is signed with the DEEPS KASKAD test
  certificate (`CN=DEEPS KASKAD App VPN Test`). Windows loads it only with
  Secure Boot disabled and `testsigning` enabled. This is a laboratory setup;
  the private key is not part of this repository.
- For regular distribution, the driver must be attestation-signed through the
  Microsoft Hardware Developer Program, as described in `RELEASE.md`.

## License

The upstream project is available under the Mozilla Public License 2.0 or the
GNU General Public License 3.0 or later. This fork is distributed under the
**Mozilla Public License 2.0** (see `LICENSE-MPL.txt`). Files received from
upstream keep their original copyright notices, and the exact changes are
recorded in `patches/`. The source of every modified file is in this
repository, which satisfies the source availability requirement of the
license.

Wintun, the WireGuard client and other components shipped with the DEEPS
KASKAD MSI are not part of this repository and keep their own licenses.
