#!/usr/bin/env python3
"""A plain TCP forwarder for online_real.py's shaped runs, meant to run inside WSL2.

Windows game  --TCP-->  WSL (this forwarder, its eth0 under `tc netem`)  --TCP-->  the relay (wrangler dev on Windows)

The forwarder adds nothing itself: every byte goes through as it comes. The shaping is the kernel's: netem on WSL's
eth0 delays and drops the IP packets of both legs, so the game's real TCP stack retransmits, its WebSocket stalls
and its sealed frames arrive late, exactly as on a bad home or phone link. Python standard library only.

usage: python3 online_fwd.py LISTEN_PORT TARGET_HOST TARGET_PORT
"""
import asyncio
import sys


async def pipe(reader, writer):
    try:
        while True:
            data = await reader.read(65536)
            if not data:
                break
            writer.write(data)
            await writer.drain()
    except (ConnectionError, OSError):
        pass
    finally:
        try:
            writer.close()
        except Exception:
            pass


async def main():
    listen, host, port = int(sys.argv[1]), sys.argv[2], int(sys.argv[3])

    async def handle(r1, w1):
        try:
            r2, w2 = await asyncio.open_connection(host, port)
        except OSError as e:
            print("fwd: can't reach %s:%d: %s" % (host, port, e), flush=True)
            w1.close()
            return
        print("fwd: connection from %s" % (w1.get_extra_info("peername"),), flush=True)
        await asyncio.gather(pipe(r1, w2), pipe(r2, w1))

    srv = await asyncio.start_server(handle, "0.0.0.0", listen)
    print("fwd: listening on %d -> %s:%d" % (listen, host, port), flush=True)
    async with srv:
        await srv.serve_forever()


if __name__ == "__main__":
    asyncio.run(main())
