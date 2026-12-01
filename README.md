# rpcrt4

What `rpcrt4` looks like in every Windows build since Windows 10: its classes,
functions, types and vtables, recovered by [Windissect](https://github.com/razecrs/windissect).

46 distinct binaries so far. Each is one commit, tagged `bin-<key>`.
`windows.json` lists every Windows build and the binary it shipped.

Commits follow build numbers, not release dates. Windows 10 kept getting updates after
Windows 11 began, so a 2025 Windows 10 binary can sit before a 2021 Windows 11 one, and
neighbouring commits can be different Windows versions: compare two specific binaries
rather than reading a big diff between neighbours as one update.

Unofficial: not affiliated with or endorsed by Microsoft. This is analysis output only;
no Microsoft binaries or PDBs are stored here.

## Read it

- `headers/`: recovered C++ class headers.
- `rust/`: generated Rust bindings.
- `structure/`: everything Windissect knows, without addresses, one record per line.
  This is the part to diff.
- `layout/`: the addresses, by record.

## Compare two binaries

```sh
git diff bin-<old key> bin-<new key> -- structure headers
```

The full IR of each binary, with the evidence behind every claim, is attached to the
release of the same name. Without it, rebuild everything but the evidence from the repo:

```sh
windissect rewindows join . --without-build --out ir.json
windissect diff old.json ir.json --markdown-out changes.md
```

Binaries and PDBs come from Microsoft's symbol server, found through
[Winbindex](https://winbindex.m417z.com) by m417z.

## Binaries

| binary | first shipped in | analysis |
| --- | --- | ---: |
| `1436498107-DDBB693758FE4495B7E47E0BF144D3BC-1` | Windows 10.0.10240.0 | 3 |
| `1460182192-B578A9AF219C4E5CBF9FC508D273F6BC-1` | Windows 10.0.10240.17071 | 3 |
| `1505795268-6668A296015745D48B7B5E4F267281BC-1` | Windows 10.0.10240.17643 | 3 |
| `1514848663-FB2F3A1027E740C58B7D6B467CE10E19-1` | Windows 10.0.10240.17738 | 3 |
| `1519883046-D29DD9C38B4143518E517F823A361EEA-1` | Windows 10.0.10240.17797 | 3 |
| `1527672568-845687E94D0B426990C13B370DA1B074-1` | Windows 10.0.10240.17889 | 3 |
| `1540439490-89C2BCC3C6E84DA1A4F62A7C511CEA32-1` | Windows 10.0.10240.18036 | 3 |
| `1543900587-560AEFDD9ECB459289D80268F293FC41-1` | Windows 10.0.10240.18063 | 3 |
| `1551853608-06EE137FFA8E4F859684160BD1A71B32-1` | Windows 10.0.10240.18158 | 3 |
| `1571887685-BF21F5E104B84081BD76B8C236881CB8-1` | Windows 10.0.10240.18395 | 3 |
| `1599027331-7A3064F430F449A4A68D9C81685A9D40-1` | Windows 10.0.10240.18696 | 3 |
| `1610066578-80078CF826EB4D8DBD1DD657CE628354-1` | Windows 10.0.10240.18818 | 3 |
| `1617872025-F679C4BF6D93424384E57963CE269E73-1` | Windows 10.0.10240.18906 | 3 |
| `1633412831-2E89DD010DD642C3B2B28E353629C213-1` | Windows 10.0.10240.19086 | 3 |
| `1635825171-7E60BF0272E4451AAA852B90FB21ED2F-1` | Windows 10.0.10240.19119 | 3 |
| `1641360075-F3EF8204FC3C44C19D6CC71809381CD5-1` | Windows 10.0.10240.19177 | 3 |
| `1648622428-EA5C04881F4B41AF92BDE1F4B0E743E4-1` | Windows 10.0.10240.19265 | 3 |
| `1651535495-C40617D0DFC9476D811B440C9B854109-1` | Windows 10.0.10240.19297 | 3 |
| `1672981682-8EB42A5D00EE44EE8EA486BD5DF0AA4C-1` | Windows 10.0.10240.19685 | 3 |
| `1678353987-616728E9C0D246EA9349E527F8840CF6-1` | Windows 10.0.10240.19805 | 3 |
| `1680158111-CB7BCE8AF3A64C288EADAEBC9169B4CC-1` | Windows 10.0.10240.19869 | 3 |
| `1682743760-040FC9F75DF144129150323A3FEA633A-1` | Windows 10.0.10240.19926 | 3 |
| `1688500976-08E57F85361949C5AD80D93FAD514DE3-1` | Windows 10.0.10240.20048 | 3 |
| `1691550854-6C7BF71675E84230B8C0C23BFE650F9B-1` | Windows 10.0.10240.20162 | 3 |
| `1696537849-552D4C8387974A59A2703FC1219AD4AE-1` | Windows 10.0.10240.20232 | 3 |
| `1699941451-D86503157D204B698E23B4E3A1C12AC9-1` | Windows 10.0.10240.20345 | 3 |
| `1705987435-07E72F2506DA4C428F624FC3CF434B1B-1` | Windows 10.0.10240.20469 | 3 |
| `1711774551-DD8DA9473B1C4272A809844C1390544A-1` | Windows 10.0.10240.20596 | 3 |
| `1717731052-255B82DAB47146878845D3C7FCA1768E-1` | Windows 10.0.10240.20680 | 3 |
| `1719469405-0325A61874F841ECAA4ACB2B7914CE7D-1` | Windows 10.0.10240.20710 | 3 |
| `1722581647-AF6AFE20E7414E41B3826A1401868994-1` | Windows 10.0.10240.20751 | 3 |
| `1723700256-E823413F4D7542919EE869A9309823DB-1` | Windows 10.0.10240.20766 | 3 |
| `1446171925-7122402061FA4463A2A6BB0FF875F32E-1` | Windows 10.0.10586.0 | 3 |
| `1461384940-89365D68BFCA4E2F86723CCBE0D92478-1` | Windows 10.0.10586.494 | 3 |
| `1505370016-0A7F9DDA760740D0976ABEA6205A11F8-1` | Windows 10.0.10586.1176 | 3 |
| `1514830312-F5AB105A7DFD40A3BE33CB3EE07344D1-1` | Windows 10.0.10586.1356 | 3 |
| `1519886292-2F22207825434F238BD429BDEA561A66-1` | Windows 10.0.10586.1478 | 3 |
| `1468635127-AF744D5DA93D46F3B008B65A080028B2-1` | Windows 10.0.14393.0 | 3 |
| `1470453967-FA768F13DFD14928A0B98DC77FD1F07F-1` | Windows 10.0.14393.82 | 3 |
| `1505427582-B51FBC4EF0734493AE5A9C56F2AB4E6F-1` | Windows 10.0.14393.1737 | 3 |
| `1505700954-04B3696CB27A45A08EBFF0263C61A64B-1` | Windows 10.0.14393.1770 | 3 |
| `1514781311-B42CBE4CAB1D40F296A638A4DD182868-1` | Windows 10.0.14393.2007 | 3 |
| `1519978161-12F306A030A747E09E3905347CBF4D26-1` | Windows 10.0.14393.2125 | 3 |
| `1520312928-0BCF82B1A7234030B2952D6CC618BE9B-1` | Windows 10.0.14393.2155 | 3 |
| `1528436262-C24360FC043C49798428443F106903E8-1` | Windows 10.0.14393.2312 | 3 |
| `1540436973-8897FFCF043C4C379449A8D5740470AE-1` | Windows 10.0.14393.2608 | 3 |
