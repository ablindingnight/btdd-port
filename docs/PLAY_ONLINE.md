# Playing online with a friend

Two PCs, one game: the **host** is player 1, the **joiner** is player 2. Try a join code first for internet play. Both networks affect whether it works.

Not needed for two players on **one PC**: plug in two gamepads (or share the keyboard) and press PLAY.
On the **same home network** (same Wi-Fi/router): the joiner can simply use **OR JOIN AN ADDRESS** with the
host PC's local address and port, e.g. `192.168.1.20:7845` (the host finds its IPv4 address in Windows
Settings -> Network -> properties). If VPN or extra adapters confuse a code, use the LAN address directly.

## Before you start (both players)
- Same game files: the same Pond to Pavement build and the same `Battletoads-Double Dragon (USA).nes`.
- Same gameplay mods and cheats (Mods / Cheats pages). Picture settings (shaders, scale) can differ.
- Same **PPU** setting (Display page; leave it at the default if unsure).
- Have a chat open (Discord, text messages): you will send each other a short code.

## Host (player 1)
1. Open Pond to Pavement, go to **ONLINE** and press **HOST GAME** (or in the game: Esc -> Online 2-player ->
   Host game).
2. The game window shows a big **PLAYER 2 JOIN CODE** card (`BT1-.....`, in two groups so it is easy to read
   out). The game tries to copy the initial code. A **LAN only** card can
   change when discovery finishes. Use COPY on the launcher's ONLINE page or Esc -> Online 2-player ->
   **Copy my join code** to share the latest one. A LAN-only code needs a shared local network.
3. Wait. When it says **"connected: you are player 1"**, press Start on the title and play.

## Joiner (player 2)
1. Copy the host's code from the chat (the whole `BT1-...` text).
2. In Pond to Pavement go to **ONLINE**, press **PASTE**, then **JOIN** (or in the game: Esc -> Online 2-player
   -> Join with code, which reads the clipboard).
3. The window shows **"Connecting to player 1..."**, then **"connected: you are player 2"** and
   **"WAITING FOR THE HOST to press Start"** until the host starts the game.

Each of you plays with your own **player 1** keys or your own gamepad (gamepads work online).

## If it does not connect within about 20 seconds
- **Joined an address?** Check that player 1 is hosting, the address is current and both players agree
  on the host's UDP port. On guest Wi-Fi, devices may be isolated. Address joins have no return code.
- **Joined by code?** When the game shows **MY CODE**, send the current code back to the host.
  The host can use Esc -> Online 2-player -> **Paste player 2's code**. Both games then try to reach
  each other. If the card says LAN only, use the host's LAN address on the same network.
- **Test my connection** runs in the Online menu before a session. Stay on that page for results.
  It checks UPnP and STUN independently and makes no router changes. No STUN response can mean a
  server, name lookup or network problem. A public address alone does not guarantee a connection.
- With symmetric NAT, two routers or carrier-grade NAT (CGNAT), direct internet play can fail.
  Try switching hosts or using the host's address on a private VPN shared by the two players.
  Forwarding a port on one home router cannot guarantee a path through the provider's network.
- Hosting asks the router for a one-hour UPnP mapping and renews it while hosting. A router that
  requires permanent leases can retain the mapping after a crash or failed cleanup. Normal Leave
  requests removal. Check the router if the log reports a removal error. Disabling STUN leaves UPnP on.

## Messages you may see
| Message | Meaning |
|---|---|
| Cannot play together: different game ROM files / versions / PPU setting / mods | Make that setting the same on both PCs, then host and join again. |
| player 2 left the game / player 1 left the game | The other player closed the game or pressed Leave. |
| lost the connection: nothing from player N for 6 s | Their game stopped or the internet dropped. Esc -> Leave, then host and join again. |
| desync (the host gets **Resync** in the menu) | The two games drifted apart (should not happen). Host: Esc -> Resync. Both continue from the host's game. |

## Good to know
- The window title shows the ping. Above ~150 ms, raise **Input delay** to 2 (Online page; the host's value is
  used) for fewer corrections.
- Opening the menu pauses the game for both of you; the connection stays up.
- Save states work online: either of you presses **F6** (save) or **F7** (load) on the current slot, and both games
  save or load the same moment. A load pauses for a second ("Loading slot 3... waiting for player 2"); press F7
  again to cancel it. The host's slots are used (also ones the host saved alone): the friend's game receives the
  save if it does not have it. The friend's online saves go to a separate `online` folder, so their own slots are
  never overwritten. Rewind and fast forward stay off online.
- Share codes privately. A code includes a local address and may include a public address.
  STUN contacts the configured service (Google by default) and may try Cloudflare as a fallback.
  These requests expose your network address to the service. The game runs between the two peers.
