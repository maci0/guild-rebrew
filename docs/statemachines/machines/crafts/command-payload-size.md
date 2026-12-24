# Command packet length by command id

Generated from [`data/crafts/command-payload-size.json`](../../data/crafts/command-payload-size.json). Do not edit.

[Atlas](../../README.md) / [crafts](README.md) / [All systems of the game](../app/game-systems.md) / [Crafts overview](crafts-overview.md)

ahm_GetCommandPayloadSize returns the length in bytes of a command packet from its first byte, the command id. The command queue and the network code call it for every packet they enqueue or send. Most ids have a fixed length; four have a length that depends on the packet contents.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/command-payload-size)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 6 | 98 | `*cmd_payload` |

Reviewed: a second reader compared every transition with the code.

![Command packet length by command id](../../svg/crafts/command-payload-size.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "switch (command id)" as s1
    state "Length known" as s2
    state "Counted entries (0x18)" as s3
    state "Walking entry list (0x16, 0x17)" as s4
    state "Default length 0x91" as s5
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: size
    s1 --> s2: [opcode == 0x3]
    s1 --> s2: [opcode == 0x4]
    s1 --> s2: [opcode == 0x8]
    s1 --> s2: [opcode == 0xa]
    s1 --> s2: [opcode == 0xb]
    s1 --> s2: [opcode == 0xc]
    s1 --> s2: [opcode == 0xd]
    s1 --> s2: [opcode == 0xf]
    s1 --> s2: [opcode == 0x11]
    s1 --> s2: [opcode == 0x12]
    s1 --> s2: [opcode == 0x13]
    s1 --> s2: [opcode == 0x14]
    s1 --> s2: [opcode == 0x15]
    s1 --> s4: [opcode == 0x16]
    s1 --> s4: [opcode == 0x17]
    s1 --> s3: [opcode == 0x18]
    s1 --> s2: [opcode == 0x19]
    s1 --> s2: [opcode == 0x1a]
    s1 --> s2: [opcode == 0x1b]
    s1 --> s2: [opcode == 0x1c]
    s1 --> s2: [opcode == 0x1d]
    s1 --> s2: [opcode == 0x1e]
    s1 --> s2: [opcode == 0x20 && sub == 0xe]
    s1 --> s2: [opcode == 0x20]
    s1 --> s2: [opcode == 0x21]
    s1 --> s2: [opcode == 0x22]
    s1 --> s2: [opcode == 0x23]
    s1 --> s2: [opcode == 0x24]
    s1 --> s2: [opcode == 0x25]
    s1 --> s2: [opcode == 0x26]
    s1 --> s2: [opcode == 0x27]
    s1 --> s2: [opcode == 0x28]
    s1 --> s2: [opcode == 0x29]
    s1 --> s2: [opcode == 0x2a]
    s1 --> s2: [opcode == 0x2b]
    s1 --> s2: [opcode == 0x2c]
    s1 --> s2: [opcode == 0x2d]
    s1 --> s2: [opcode == 0x2e]
    s1 --> s2: [opcode == 0x2f]
    s1 --> s2: [opcode == 0x30]
    s1 --> s2: [opcode == 0x31]
    s1 --> s2: [opcode == 0x32]
    s1 --> s2: [opcode == 0x33]
    s1 --> s2: [opcode == 0x34]
    s1 --> s2: [opcode == 0x35]
    s1 --> s2: [opcode == 0x36]
    s1 --> s2: [opcode == 0x37]
    s1 --> s2: [opcode == 0x38]
    s1 --> s2: [opcode == 0x39]
    s1 --> s2: [opcode == 0x3a]
    s1 --> s2: [opcode == 0x3b]
    s1 --> s2: [opcode == 0x3c]
    s1 --> s2: [opcode == 0x3d]
    s1 --> s2: [opcode == 0x3e]
    s1 --> s2: [opcode == 0x40]
    s1 --> s2: [opcode == 0x41]
    s1 --> s2: [opcode == 0x42]
    s1 --> s2: [opcode == 0x43]
    s1 --> s2: [opcode == 0x44]
    s1 --> s2: [opcode == 0x45]
    s1 --> s2: [opcode == 0x46]
    s1 --> s2: [opcode == 0x47]
    s1 --> s2: [opcode == 0x48]
    s1 --> s2: [opcode == 0x49]
    s1 --> s2: [opcode == 0x4a]
    s1 --> s2: [opcode == 0x4b]
    s1 --> s2: [opcode == 0x4c]
    s1 --> s2: [opcode == 0x4d]
    s1 --> s2: [opcode == 0x4e]
    s1 --> s2: [opcode == 0x4f]
    s1 --> s2: [opcode == 0x50]
    s1 --> s2: [opcode == 0x51]
    s1 --> s2: [opcode == 0x52]
    s1 --> s2: [opcode == 0x53]
    s1 --> s2: [opcode == 0x54]
    s1 --> s2: [opcode == 0x55]
    s1 --> s2: [opcode == 0x56]
    s1 --> s2: [opcode == 0x57]
    s1 --> s2: [opcode == 0x58]
    s1 --> s2: [opcode == 0x5a]
    s1 --> s2: [opcode == 0x5b]
    s1 --> s2: [opcode == 0x5c]
    s1 --> s2: [opcode == 0x5d]
    s1 --> s2: [opcode == 0x5e]
    s1 --> s2: [opcode == 0x5f]
    s1 --> s2: [opcode == 0x60]
    s1 --> s2: [opcode == 0x61]
    s1 --> s2: [opcode == 0x62]
    s1 --> s2: [opcode == 0x63]
    s1 --> s2: [opcode == 0x64]
    s1 --> s2: [opcode == 0x66]
    s1 --> s2: [opcode == 0x67]
    s1 --> s2: [opcode == 0x68]
    s1 --> s2: [opcode == 0x69]
    s1 --> s5
    s4 --> s4: entry [count ＞ 0]
    s4 --> s2: entry
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No packet is being measured. |  |
| switch (command id) |  | choice | The command id selects the length rule. Ids 0x03 to 0x69 have their own cases. |  |
| Length known |  | normal | The packet length is determined and stored in the queue node. |  |
| Counted entries (0x18) |  | normal | The length was computed from the entry count in the packet. |  |
| Walking entry list (0x16, 0x17) |  | normal | The attribute list commands carry entries of different sizes, so the function walks them one by one. |  |
| Default length 0x91 | `0x91` | normal | The id is not in the table. The largest packet size is assumed so nothing is cut off. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | size |  | switch (command id) | A command packet is about to be queued or sent and its length is needed. Byte 0 of the packet is the command id. | `bytes = 0` |  | `ahm_GetCommandPayloadSize.c:17` |
| 1 | switch (command id) | automatic | `opcode == 0x3` | Length known | Command 0x03 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x1c (28) bytes long. | `bytes = 0x1c` |  | `ahm_GetCommandPayloadSize.c:18` |
| 2 | switch (command id) | automatic | `opcode == 0x4` | Length known | Command 0x04 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x11 (17) bytes long. | `bytes = 0x11` |  | `ahm_GetCommandPayloadSize.c:44` |
| 3 | switch (command id) | automatic | `opcode == 0x8` | Length known | Command 0x08 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x14 (20) bytes long. | `bytes = 0x14` |  | `ahm_GetCommandPayloadSize.c:46` |
| 4 | switch (command id) | automatic | `opcode == 0xa` | Length known | Command 0x0a is cmdt_ALLOC_RAUM (inferred name: create a room). Its packet is always 0x50 (80) bytes long. | `bytes = 0x50` |  | `ahm_GetCommandPayloadSize.c:70` |
| 5 | switch (command id) | automatic | `opcode == 0xb` | Length known | Command 0x0b is cmdt_ALLOC_SPIELER (inferred name: create a player (Spieler) character). Its packet is always 0x2a (42) bytes long. | `bytes = 0x2a` |  | `ahm_GetCommandPayloadSize.c:72` |
| 6 | switch (command id) | automatic | `opcode == 0xc` | Length known | Command 0x0c is cmdt_ALLOC_CLIENT_SPIELER (inferred name: create the player of a network client). Its packet is always 0x49 (73) bytes long. | `bytes = 0x49` |  | `ahm_GetCommandPayloadSize.c:74` |
| 7 | switch (command id) | automatic | `opcode == 0xd` | Length known | Command 0x0d is cmdt_CHANGE_PLAYER_IDENTITY (inferred name: change a player's identity data). Its packet is always 0x18 (24) bytes long. | `bytes = 0x18` |  | `ahm_GetCommandPayloadSize.c:129` |
| 8 | switch (command id) | automatic | `opcode == 0xf` | Length known | Command 0x0f is cmdt_MOVE_CREDITS (inferred name: move money between two entities). Its packet is always 0x21 (33) bytes long. | `bytes = 0x21` |  | `ahm_GetCommandPayloadSize.c:76` |
| 9 | switch (command id) | automatic | `opcode == 0x11` | Length known | Command 0x11 is cmdt_SELL_OBJEKT (inferred name: sell goods (Objekt)). Its packet is always 0x27 (39) bytes long. | `bytes = 0x27` |  | `ahm_GetCommandPayloadSize.c:80` |
| 10 | switch (command id) | automatic | `opcode == 0x12` | Length known | Command 0x12 is cmdt_PROD_OBJEKT (inferred name: produce goods). Its packet is always 0x1e (30) bytes long. | `bytes = 0x1e` |  | `ahm_GetCommandPayloadSize.c:84` |
| 11 | switch (command id) | automatic | `opcode == 0x13` | Length known | Command 0x13 is cmdt_MOVE_OBJEKT (inferred name: move goods between stores). Its packet is always 0x1c (28) bytes long. | `bytes = 0x1c` |  | `ahm_GetCommandPayloadSize.c:20` |
| 12 | switch (command id) | automatic | `opcode == 0x14` | Length known | Command 0x14 is cmdt_CLEAR_LAGERSLOT (inferred name: empty a storage (Lager) slot). Its packet is always 0x16 (22) bytes long. | `bytes = 0x16` |  | `ahm_GetCommandPayloadSize.c:88` |
| 13 | switch (command id) | automatic | `opcode == 0x15` | Length known | Command 0x15 is cmdt_ALLOC_OBJEKT (inferred name: create goods). Its packet is always 0x39 (57) bytes long. | `bytes = 0x39` |  | `ahm_GetCommandPayloadSize.c:90` |
| 14 | switch (command id) | automatic | `opcode == 0x16` | Walking entry list (0x16, 0x17) | Command 0x16 is cmdt_CHANGE_ATTRIBUTE (inferred name: change attributes by a list of deltas). Its packet is a 0x15 byte header followed by a list of entries of varying length. |  |  | `ahm_GetCommandPayloadSize.c:92` |
| 15 | switch (command id) | automatic | `opcode == 0x17` | Walking entry list (0x16, 0x17) | Command 0x17 is cmdt_SET_ATTRIBUTE (inferred name: set attributes from a list of values). Its packet is a 0x15 byte header followed by a list of entries of varying length. |  |  | `ahm_GetCommandPayloadSize.c:93` |
| 16 | switch (command id) | automatic | `opcode == 0x18` | Counted entries (0x18) | Command 0x18 is cmdt_CHANGE_DESIRE (inferred name: change desire values by a list). Its packet is a 0x15 byte header followed by 5 bytes per entry; byte 0x14 holds the entry count. | `bytes = count * 5 + 0x15` |  | `ahm_GetCommandPayloadSize.c:111` |
| 17 | switch (command id) | automatic | `opcode == 0x19` | Length known | Command 0x19 is cmdt_CHANGE_BITS (inferred name: change flag bits). Its packet is always 0x24 (36) bytes long. | `bytes = 0x24` |  | `ahm_GetCommandPayloadSize.c:113` |
| 18 | switch (command id) | automatic | `opcode == 0x1a` | Length known | Command 0x1a is cmdt_CHANGE_FLOAT (inferred name: change a float field). Its packet is always 0x1c (28) bytes long. | `bytes = 0x1c` |  | `ahm_GetCommandPayloadSize.c:22` |
| 19 | switch (command id) | automatic | `opcode == 0x1b` | Length known | Command 0x1b is cmdt_COPY_ENTITY_DATA (inferred name: copy entity data (also used for messages between characters)). Its packet is always 0x28 (40) bytes long. | `bytes = 0x28` |  | `ahm_GetCommandPayloadSize.c:229` |
| 20 | switch (command id) | automatic | `opcode == 0x1c` | Length known | Command 0x1c is cmdt_SET_HE (inferred name: set a character action (HE)). Its packet is always 0x14 (20) bytes long. | `bytes = 0x14` |  | `ahm_GetCommandPayloadSize.c:48` |
| 21 | switch (command id) | automatic | `opcode == 0x1d` | Length known | Command 0x1d is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x5f (95) bytes long. | `bytes = 0x5f` |  | `ahm_GetCommandPayloadSize.c:123` |
| 22 | switch (command id) | automatic | `opcode == 0x1e` | Length known | Command 0x1e is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x1e (30) bytes long. | `bytes = 0x1e` |  | `ahm_GetCommandPayloadSize.c:86` |
| 23 | switch (command id) | automatic | `opcode == 0x20 && sub == 0xe` | Length known | Command 0x20 is cmdt_SYS_MESSAGE (inferred name: system message). With sub type 0xe at byte 0x10 the packet is only the 0x11 byte header. | `bytes = 0x11` |  | `ahm_GetCommandPayloadSize.c:125` |
| 24 | switch (command id) | automatic | `opcode == 0x20` | Length known | Command 0x20 with any other sub type carries a 0x7c byte body after the header, 0x8d bytes in all (cm_RequestSysMessage copies 0x7c bytes of sub type data there). | `bytes = 0x8d` |  | `ahm_GetCommandPayloadSize.c:125` |
| 25 | switch (command id) | automatic | `opcode == 0x21` | Length known | Command 0x21 is cmdt_KILL_SPIELER (inferred name: remove a player character). Its packet is always 0x18 (24) bytes long. | `bytes = 0x18` |  | `ahm_GetCommandPayloadSize.c:131` |
| 26 | switch (command id) | automatic | `opcode == 0x22` | Length known | Command 0x22 is cmdt_ADD_STRAFTAT (inferred name: record a crime (Straftat)). Its packet is always 0x3d (61) bytes long. | `bytes = 0x3d` |  | `ahm_GetCommandPayloadSize.c:127` |
| 27 | switch (command id) | automatic | `opcode == 0x23` | Length known | Command 0x23 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x18 (24) bytes long. | `bytes = 0x18` |  | `ahm_GetCommandPayloadSize.c:133` |
| 28 | switch (command id) | automatic | `opcode == 0x24` | Length known | Command 0x24 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x18 (24) bytes long. | `bytes = 0x18` |  | `ahm_GetCommandPayloadSize.c:135` |
| 29 | switch (command id) | automatic | `opcode == 0x25` | Length known | Command 0x25 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x1c (28) bytes long. | `bytes = 0x1c` |  | `ahm_GetCommandPayloadSize.c:24` |
| 30 | switch (command id) | automatic | `opcode == 0x26` | Length known | Command 0x26 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x18 (24) bytes long. | `bytes = 0x18` |  | `ahm_GetCommandPayloadSize.c:137` |
| 31 | switch (command id) | automatic | `opcode == 0x27` | Length known | Command 0x27 is cmdt_ALLOC_CUTSCENE (inferred name: start a cutscene). Its packet is always 0x18 (24) bytes long. | `bytes = 0x18` |  | `ahm_GetCommandPayloadSize.c:139` |
| 32 | switch (command id) | automatic | `opcode == 0x28` | Length known | Command 0x28 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x14 (20) bytes long. | `bytes = 0x14` |  | `ahm_GetCommandPayloadSize.c:50` |
| 33 | switch (command id) | automatic | `opcode == 0x29` | Length known | Command 0x29 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x18 (24) bytes long. | `bytes = 0x18` |  | `ahm_GetCommandPayloadSize.c:141` |
| 34 | switch (command id) | automatic | `opcode == 0x2a` | Length known | Command 0x2a is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x18 (24) bytes long. | `bytes = 0x18` |  | `ahm_GetCommandPayloadSize.c:143` |
| 35 | switch (command id) | automatic | `opcode == 0x2b` | Length known | Command 0x2b is cmdt_REMOVE_LINKED_OBJECT (inferred name: remove a linked object). Its packet is always 0x1c (28) bytes long. | `bytes = 0x1c` |  | `ahm_GetCommandPayloadSize.c:26` |
| 36 | switch (command id) | automatic | `opcode == 0x2c` | Length known | Command 0x2c is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x21 (33) bytes long. | `bytes = 0x21` |  | `ahm_GetCommandPayloadSize.c:78` |
| 37 | switch (command id) | automatic | `opcode == 0x2d` | Length known | Command 0x2d is cmdt_ALLOC_THEMA_PREDIGT (inferred name: set a sermon topic (Thema Predigt)). Its packet is always 0x1f (31) bytes long. | `bytes = 0x1f` |  | `ahm_GetCommandPayloadSize.c:157` |
| 38 | switch (command id) | automatic | `opcode == 0x2e` | Length known | Command 0x2e is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x20 (32) bytes long. | `bytes = 0x20` |  | `ahm_GetCommandPayloadSize.c:161` |
| 39 | switch (command id) | automatic | `opcode == 0x2f` | Length known | Command 0x2f is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x3c (60) bytes long. | `bytes = 0x3c` |  | `ahm_GetCommandPayloadSize.c:165` |
| 40 | switch (command id) | automatic | `opcode == 0x30` | Length known | Command 0x30 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x3c (60) bytes long. | `bytes = 0x3c` |  | `ahm_GetCommandPayloadSize.c:167` |
| 41 | switch (command id) | automatic | `opcode == 0x31` | Length known | Command 0x31 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x14 (20) bytes long. | `bytes = 0x14` |  | `ahm_GetCommandPayloadSize.c:52` |
| 42 | switch (command id) | automatic | `opcode == 0x32` | Length known | Command 0x32 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x30 (48) bytes long. | `bytes = 0x30` |  | `ahm_GetCommandPayloadSize.c:173` |
| 43 | switch (command id) | automatic | `opcode == 0x33` | Length known | Command 0x33 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x18 (24) bytes long. | `bytes = 0x18` |  | `ahm_GetCommandPayloadSize.c:145` |
| 44 | switch (command id) | automatic | `opcode == 0x34` | Length known | Command 0x34 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x1c (28) bytes long. | `bytes = 0x1c` |  | `ahm_GetCommandPayloadSize.c:28` |
| 45 | switch (command id) | automatic | `opcode == 0x35` | Length known | Command 0x35 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x5d (93) bytes long. | `bytes = 0x5d` |  | `ahm_GetCommandPayloadSize.c:176` |
| 46 | switch (command id) | automatic | `opcode == 0x36` | Length known | Command 0x36 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x1c (28) bytes long. | `bytes = 0x1c` |  | `ahm_GetCommandPayloadSize.c:30` |
| 47 | switch (command id) | automatic | `opcode == 0x37` | Length known | Command 0x37 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x45 (69) bytes long. | `bytes = 0x45` |  | `ahm_GetCommandPayloadSize.c:178` |
| 48 | switch (command id) | automatic | `opcode == 0x38` | Length known | Command 0x38 is cmdt_SET_GEB_BESITZER (inferred name: set the owner of a building (Gebaeude Besitzer)). Its packet is always 0x1c (28) bytes long. | `bytes = 0x1c` |  | `ahm_GetCommandPayloadSize.c:32` |
| 49 | switch (command id) | automatic | `opcode == 0x39` | Length known | Command 0x39 is cmdt_SET_WOHNSITZ (inferred name: set a residence (Wohnsitz)). Its packet is always 0x18 (24) bytes long. | `bytes = 0x18` |  | `ahm_GetCommandPayloadSize.c:147` |
| 50 | switch (command id) | automatic | `opcode == 0x3a` | Length known | Command 0x3a is cmdt_SET_GEB_UPGRADE (inferred name: set a building upgrade). Its packet is always 0x18 (24) bytes long. | `bytes = 0x18` |  | `ahm_GetCommandPayloadSize.c:149` |
| 51 | switch (command id) | automatic | `opcode == 0x3b` | Length known | Command 0x3b is cmdt_DESTROY_BUILDING (inferred name: destroy a building). Its packet is always 0x14 (20) bytes long. | `bytes = 0x14` |  | `ahm_GetCommandPayloadSize.c:54` |
| 52 | switch (command id) | automatic | `opcode == 0x3c` | Length known | Command 0x3c is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x20 (32) bytes long. | `bytes = 0x20` |  | `ahm_GetCommandPayloadSize.c:163` |
| 53 | switch (command id) | automatic | `opcode == 0x3d` | Length known | Command 0x3d is cmdt_EMPLOY_WORKER (inferred name: employ a worker). Its packet is always 0x27 (39) bytes long. | `bytes = 0x27` |  | `ahm_GetCommandPayloadSize.c:82` |
| 54 | switch (command id) | automatic | `opcode == 0x3e` | Length known | Command 0x3e is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x34 (52) bytes long. | `bytes = 0x34` |  | `ahm_GetCommandPayloadSize.c:184` |
| 55 | switch (command id) | automatic | `opcode == 0x40` | Length known | Command 0x40 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x2f (47) bytes long. | `bytes = 0x2f` |  | `ahm_GetCommandPayloadSize.c:192` |
| 56 | switch (command id) | automatic | `opcode == 0x41` | Length known | Command 0x41 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x4a (74) bytes long. | `bytes = 0x4a` |  | `ahm_GetCommandPayloadSize.c:196` |
| 57 | switch (command id) | automatic | `opcode == 0x42` | Length known | Command 0x42 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x14 (20) bytes long. | `bytes = 0x14` |  | `ahm_GetCommandPayloadSize.c:56` |
| 58 | switch (command id) | automatic | `opcode == 0x43` | Length known | Command 0x43 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x14 (20) bytes long. | `bytes = 0x14` |  | `ahm_GetCommandPayloadSize.c:58` |
| 59 | switch (command id) | automatic | `opcode == 0x44` | Length known | Command 0x44 is cmdt_ASSIGN_OFFICE (inferred name: assign an office (Amt)). Its packet is always 0x17 (23) bytes long. | `bytes = 0x17` |  | `ahm_GetCommandPayloadSize.c:198` |
| 60 | switch (command id) | automatic | `opcode == 0x45` | Length known | Command 0x45 is cmdt_EXECUTE_OFFICE (inferred name: use an office power). Its packet is always 0x1f (31) bytes long. | `bytes = 0x1f` |  | `ahm_GetCommandPayloadSize.c:159` |
| 61 | switch (command id) | automatic | `opcode == 0x46` | Length known | Command 0x46 is cmdt_SET_LAW (inferred name: set a law). Its packet is always 0x19 (25) bytes long. | `bytes = 0x19` |  | `ahm_GetCommandPayloadSize.c:200` |
| 62 | switch (command id) | automatic | `opcode == 0x47` | Length known | Command 0x47 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x1c (28) bytes long. | `bytes = 0x1c` |  | `ahm_GetCommandPayloadSize.c:34` |
| 63 | switch (command id) | automatic | `opcode == 0x48` | Length known | Command 0x48 is cmdt_SET_ENTITY_LEVEL (inferred name: set an entity's level). Its packet is always 0x15 (21) bytes long. | `bytes = 0x15` |  | `ahm_GetCommandPayloadSize.c:202` |
| 64 | switch (command id) | automatic | `opcode == 0x49` | Length known | Command 0x49 is cmdt_ALLOC_CHARACTER (inferred name: create a character). Its packet is always 0x36 (54) bytes long. | `bytes = 0x36` |  | `ahm_GetCommandPayloadSize.c:204` |
| 65 | switch (command id) | automatic | `opcode == 0x4a` | Length known | Command 0x4a is cmdt_KILL_TRANSPORTER (inferred name: remove a cart). Its packet is always 0x14 (20) bytes long. | `bytes = 0x14` |  | `ahm_GetCommandPayloadSize.c:60` |
| 66 | switch (command id) | automatic | `opcode == 0x4b` | Length known | Command 0x4b is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x90 (144) bytes long. | `bytes = 0x90` |  | `ahm_GetCommandPayloadSize.c:206` |
| 67 | switch (command id) | automatic | `opcode == 0x4c` | Length known | Command 0x4c is cmdt_CREATE_GEB (inferred name: create a building). Its packet is always 0x35 (53) bytes long. | `bytes = 0x35` |  | `ahm_GetCommandPayloadSize.c:210` |
| 68 | switch (command id) | automatic | `opcode == 0x4d` | Length known | Command 0x4d is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x14 (20) bytes long. | `bytes = 0x14` |  | `ahm_GetCommandPayloadSize.c:62` |
| 69 | switch (command id) | automatic | `opcode == 0x4e` | Length known | Command 0x4e is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x40 (64) bytes long. | `bytes = 0x40` |  | `ahm_GetCommandPayloadSize.c:212` |
| 70 | switch (command id) | automatic | `opcode == 0x4f` | Length known | Command 0x4f is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x34 (52) bytes long. | `bytes = 0x34` |  | `ahm_GetCommandPayloadSize.c:186` |
| 71 | switch (command id) | automatic | `opcode == 0x50` | Length known | Command 0x50 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x44 (68) bytes long. | `bytes = 0x44` |  | `ahm_GetCommandPayloadSize.c:214` |
| 72 | switch (command id) | automatic | `opcode == 0x51` | Length known | Command 0x51 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x44 (68) bytes long. | `bytes = 0x44` |  | `ahm_GetCommandPayloadSize.c:216` |
| 73 | switch (command id) | automatic | `opcode == 0x52` | Length known | Command 0x52 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x1c (28) bytes long. | `bytes = 0x1c` |  | `ahm_GetCommandPayloadSize.c:36` |
| 74 | switch (command id) | automatic | `opcode == 0x53` | Length known | Command 0x53 is cmdt_ELECTION_OR_TRADE (inferred name; it clears or buys from the evidence offer of a Dunkle Ecke, see cm-election-or-trade). Its packet is always 0x24 (36) bytes long. | `bytes = 0x24` |  | `ahm_GetCommandPayloadSize.c:115` |
| 75 | switch (command id) | automatic | `opcode == 0x54` | Length known | Command 0x54 is cmdt_JOIN_LEAVE_ELECTION (inferred name: join or leave an election). Its packet is always 0x1c (28) bytes long. | `bytes = 0x1c` |  | `ahm_GetCommandPayloadSize.c:38` |
| 76 | switch (command id) | automatic | `opcode == 0x55` | Length known | Command 0x55 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x61 (97) bytes long. | `bytes = 0x61` |  | `ahm_GetCommandPayloadSize.c:218` |
| 77 | switch (command id) | automatic | `opcode == 0x56` | Length known | Command 0x56 is cmdt_COND_WRITE2 (inferred name: conditional write). Its packet is always 0x38 (56) bytes long. | `bytes = 0x38` |  | `ahm_GetCommandPayloadSize.c:220` |
| 78 | switch (command id) | automatic | `opcode == 0x57` | Length known | Command 0x57 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x14 (20) bytes long. | `bytes = 0x14` |  | `ahm_GetCommandPayloadSize.c:64` |
| 79 | switch (command id) | automatic | `opcode == 0x58` | Length known | Command 0x58 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x14 (20) bytes long. | `bytes = 0x14` |  | `ahm_GetCommandPayloadSize.c:66` |
| 80 | switch (command id) | automatic | `opcode == 0x5a` | Length known | Command 0x5a is cmdt_MODIFY_HEALTH (inferred name; it changes the action points at +0x194, not the health). Its packet is always 0x18 (24) bytes long. | `bytes = 0x18` |  | `ahm_GetCommandPayloadSize.c:151` |
| 81 | switch (command id) | automatic | `opcode == 0x5b` | Length known | Command 0x5b is cmdt_MODIFY_STAMINA (inferred name; it changes the byte +0x1b1 that counts the terms a character is blocked, see cm-health-clamp). Its packet is always 0x1c (28) bytes long. | `bytes = 0x1c` |  | `ahm_GetCommandPayloadSize.c:40` |
| 82 | switch (command id) | automatic | `opcode == 0x5c` | Length known | Command 0x5c is cmdt_SIM_COMMAND (inferred name: simulation command). Its packet is always 0x1a (26) bytes long. | `bytes = 0x1a` |  | `ahm_GetCommandPayloadSize.c:222` |
| 83 | switch (command id) | automatic | `opcode == 0x5d` | Length known | Command 0x5d is cmdt_MODIFY_STAT (inferred name: change a stat). Its packet is always 0x1c (28) bytes long. | `bytes = 0x1c` |  | `ahm_GetCommandPayloadSize.c:42` |
| 84 | switch (command id) | automatic | `opcode == 0x5e` | Length known | Command 0x5e is cmdt_ALLOC_WAR_EVENT (inferred name: create a war event). Its packet is always 0x34 (52) bytes long. | `bytes = 0x34` |  | `ahm_GetCommandPayloadSize.c:188` |
| 85 | switch (command id) | automatic | `opcode == 0x5f` | Length known | Command 0x5f is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x80 (128) bytes long. | `bytes = 0x80` |  | `ahm_GetCommandPayloadSize.c:234` |
| 86 | switch (command id) | automatic | `opcode == 0x60` | Length known | Command 0x60 is cmdt_PRODUCTION (inferred name: production command). Its packet is always 0x2f (47) bytes long. | `bytes = 0x2f` |  | `ahm_GetCommandPayloadSize.c:194` |
| 87 | switch (command id) | automatic | `opcode == 0x61` | Length known | Command 0x61 is cmdt_MOVE_SLOT (inferred name: move a slot entry (graveyard)). Its packet is always 0x29 (41) bytes long. | `bytes = 0x29` |  | `ahm_GetCommandPayloadSize.c:224` |
| 88 | switch (command id) | automatic | `opcode == 0x62` | Length known | Command 0x62 is cmdt_ALLOC_GRAVEYARD_WORKER (inferred name: hire a graveyard worker). Its packet is always 0x29 (41) bytes long. | `bytes = 0x29` |  | `ahm_GetCommandPayloadSize.c:226` |
| 89 | switch (command id) | automatic | `opcode == 0x63` | Length known | Command 0x63 is cmdt_ALLOC_ALCHEMIST (inferred name: hire an alchemist). Its packet is always 0x34 (52) bytes long. | `bytes = 0x34` |  | `ahm_GetCommandPayloadSize.c:190` |
| 90 | switch (command id) | automatic | `opcode == 0x64` | Length known | Command 0x64 is cmdt_SIM_SPECIAL_ACTION (inferred name: special simulation action). Its packet is always 0x28 (40) bytes long. | `bytes = 0x28` |  | `ahm_GetCommandPayloadSize.c:231` |
| 91 | switch (command id) | automatic | `opcode == 0x66` | Length known | Command 0x66 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x18 (24) bytes long. | `bytes = 0x18` |  | `ahm_GetCommandPayloadSize.c:153` |
| 92 | switch (command id) | automatic | `opcode == 0x67` | Length known | Command 0x67 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x90 (144) bytes long. | `bytes = 0x90` |  | `ahm_GetCommandPayloadSize.c:208` |
| 93 | switch (command id) | automatic | `opcode == 0x68` | Length known | Command 0x68 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x18 (24) bytes long. | `bytes = 0x18` |  | `ahm_GetCommandPayloadSize.c:155` |
| 94 | switch (command id) | automatic | `opcode == 0x69` | Length known | Command 0x69 is an unnamed command whose purpose is not known from command_ids.h. Its packet is always 0x14 (20) bytes long. | `bytes = 0x14` |  | `ahm_GetCommandPayloadSize.c:68` |
| 95 | switch (command id) | automatic |  | Default length 0x91 | Any command id without its own case is given the maximum packet length of 0x91 bytes. | `bytes = 0x91` |  | `ahm_GetCommandPayloadSize.c:236` |
| 96 | Walking entry list (0x16, 0x17) | entry | `count > 0` | Walking entry list (0x16, 0x17) | One list entry is added: its first two bytes are an element width and a repeat count, and it occupies width times repeat plus 4 bytes. | `bytes = (bytes == 0 ? 0x15 : bytes) + width * repeat + 4`<br>`count--` |  | `ahm_GetCommandPayloadSize.c:105` |
| 97 | Walking entry list (0x16, 0x17) | entry |  | Length known | All entries are counted. The packet length is the header plus the sum of the entry lengths. | `bytes = bytes == 0 ? 0x15 : bytes` |  | `ahm_GetCommandPayloadSize.c:110` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `size` | ahm_GetCommandPayloadSize(packet) | cm_EnqueueCommand, cm_EnqueueClientPacket, cm_FlushPendingDataPackets and the server queue ask for the length. |
| `entry` | next list entry | One pass of the entry loop for commands 0x16 and 0x17. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `opcode` | input | int | 99 | 10 = cmdt_ALLOC_RAUM, 11 = cmdt_ALLOC_SPIELER, 12 = cmdt_ALLOC_CLIENT_SPIELER, 13 = cmdt_CHANGE_PLAYER_IDENTITY, 14 = cmdt_FREE, 15 = cmdt_MOVE_CREDITS, 16 = cmdt_TRANSFER_CURRENCY_NO_KILL, 17 = cmdt_SELL_OBJEKT, 18 = cmdt_PROD_OBJEKT, 19 = cmdt_MOVE_OBJEKT, 20 = cmdt_CLEAR_LAGERSLOT, 21 = cmdt_ALLOC_OBJEKT, 22 = cmdt_CHANGE_ATTRIBUTE, 23 = cmdt_SET_ATTRIBUTE, 24 = cmdt_CHANGE_DESIRE, 25 = cmdt_CHANGE_BITS, 26 = cmdt_CHANGE_FLOAT, 27 = cmdt_COPY_ENTITY_DATA, 28 = cmdt_SET_HE, 32 = cmdt_SYS_MESSAGE, 33 = cmdt_KILL_SPIELER, 34 = cmdt_ADD_STRAFTAT, 39 = cmdt_ALLOC_CUTSCENE, 43 = cmdt_REMOVE_LINKED_OBJECT, 45 = cmdt_ALLOC_THEMA_PREDIGT, 56 = cmdt_SET_GEB_BESITZER, 57 = cmdt_SET_WOHNSITZ, 58 = cmdt_SET_GEB_UPGRADE, 59 = cmdt_DESTROY_BUILDING, 61 = cmdt_EMPLOY_WORKER, 68 = cmdt_ASSIGN_OFFICE, 69 = cmdt_EXECUTE_OFFICE, 70 = cmdt_SET_LAW, 72 = cmdt_SET_ENTITY_LEVEL, 73 = cmdt_ALLOC_CHARACTER, 74 = cmdt_KILL_TRANSPORTER, 76 = cmdt_CREATE_GEB, 83 = cmdt_ELECTION_OR_TRADE, 84 = cmdt_JOIN_LEAVE_ELECTION, 86 = cmdt_COND_WRITE2, 89 = cmdt_CUTSCENE_READY, 90 = cmdt_MODIFY_HEALTH, 91 = cmdt_MODIFY_STAMINA, 92 = cmdt_SIM_COMMAND, 93 = cmdt_MODIFY_STAT, 94 = cmdt_ALLOC_WAR_EVENT, 96 = cmdt_PRODUCTION, 97 = cmdt_MOVE_SLOT, 98 = cmdt_ALLOC_GRAVEYARD_WORKER, 99 = cmdt_ALLOC_ALCHEMIST, 100 = cmdt_SIM_SPECIAL_ACTION | Command id in the first byte of the packet; it says what kind of command this is. |
| `sub` | input | int | 0 | 0..255 | Sub type at byte 0x10 of a packet with id 0x20; it changes the length of the packet. |
| `count` | input | int | 0 | 0..255 | Byte 0x14 of a 0x16, 0x17 or 0x18 packet: number of entries. |
| `width` | input | int | 4 | 0..255 | Size of one value of the next attribute list entry (first byte of the entry). |
| `repeat` | input | int | 1 | 0..255 | Number of values in the next attribute list entry (second byte of the entry). |
| `bytes` | output | int | 0 |  | Length of the whole packet in bytes, used for queueing and sending. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ahm_GetCommandPayloadSize` | C source | RELOC | GOLDTL `0x004c3a50` | [`ahm_GetCommandPayloadSize.c`](../../../../src/Develop/DieGildeAddOn/command/ahm_GetCommandPayloadSize.c) |
| `ahm_GetCommandPayloadSize` | C source | RELOC | SERVER `0x1000c710` | [`ahm_GetCommandPayloadSize.c`](../../../../src/Develop/DieGildeAddOn/command/ahm_GetCommandPayloadSize.c) |
| `CM_COMMAND_ID` | C source | UNKNOWN |  | [`command_ids.h`](../../../../src/Develop/DieGildeAddOn/command/command_ids.h) |

## Notes

- The command names are the inferred names from command_ids.h; ids without an entry there are documented with their length only.
- Edition difference: command 0x32 is 0x30 bytes in the client builds (GOLD 0x004c3180, GOLDTL 0x004c3a50, GOLDDETL 0x004b1500) and 0x34 bytes in both server variants in alchemistry_logic.c (SERVER 0x1000c710, SERVERDE 0x1000b9d0). All other cases are equal in the three source variants.
- The 0x20 rule is written as ((byte 0x10 != 0xe ? -1 : 0) & 0x7c) + 0x11.
- Cases 0x16 and 0x17 share one body. Its test for id 0x16 selects between two identical branches.
- The simulator starts the list at 0x15 on the first entry event because the header length is added when the walk begins.
