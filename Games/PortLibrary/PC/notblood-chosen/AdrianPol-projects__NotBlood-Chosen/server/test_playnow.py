#!/usr/bin/env python3
"""/playnow/, for relay.py started with PLAYNOW_PASSWORD=pw PLAYNOW_UPLOAD_TOKEN=tok:
python test_playnow.py http://127.0.0.1:8099 pw tok"""
import asyncio, io, sys, zipfile
import aiohttp

URL, PW, TOK = sys.argv[1], sys.argv[2], sys.argv[3]


async def main():
    buf = io.BytesIO()
    with zipfile.ZipFile(buf, "w") as z:
        z.writestr("BLOOD.RFF", b"x" * 1000)
    data = buf.getvalue()
    async with aiohttp.ClientSession(cookie_jar=aiohttp.CookieJar(unsafe=True)) as s:
        async with s.get(URL + "/playnow/") as r:
            assert r.status == 200 and 'name="password"' in await r.text()
        async with s.get(URL + "/playnow/blood.zip") as r:
            assert r.status == 404, "zip without the password"
        async with s.put(URL + "/playnow/blood.zip", data=data, headers={"Authorization": "Bearer wrong"}) as r:
            assert r.status == 403, "upload with a wrong token"
        async with s.put(URL + "/playnow/blood.zip", data=b"not a zip", headers={"Authorization": "Bearer " + TOK}) as r:
            assert r.status == 400, "upload of a non-zip"
        async with s.put(URL + "/playnow/blood.zip", data=data, headers={"Authorization": "Bearer " + TOK}) as r:
            assert r.status == 200 and (await r.json())["size"] == len(data)
        async with s.post(URL + "/playnow/", data={"password": "nope"}) as r:
            assert r.status == 403 and "Wrong password" in await r.text()
        async with s.get(URL + "/playnow/blood.zip") as r:
            assert r.status == 403, "zip after a wrong password: the game links to /files/"
        async with s.post(URL + "/playnow/", data={"password": PW}) as r:
            assert r.status == 200 and "Play Blood in this browser" in await r.text()
        async with s.get(URL + "/playnow/blood.zip") as r:
            assert r.status == 200 and await r.read() == data
            assert "private" in r.headers["Cache-Control"], r.headers
    # /files/: the password, then straight into the game
    game = "/play/?import=/playnow/blood.zip"
    async with aiohttp.ClientSession(cookie_jar=aiohttp.CookieJar(unsafe=True)) as s:
        async with s.get(URL + "/files", allow_redirects=False) as r:
            assert r.status == 302 and r.headers["Location"] == "/files/"
        async with s.get(URL + "/files/") as r:
            t = await r.text()
            assert r.status == 200 and 'name="password"' in t and 'action="/files/"' in t
        async with s.post(URL + "/files/", data={"password": "nope"}) as r:
            assert r.status == 403 and "Wrong password" in await r.text()
        async with s.post(URL + "/files/", data={"password": PW}, allow_redirects=False) as r:
            assert r.status == 303 and r.headers["Location"] == "/files/", r.headers
        async with s.get(URL + "/files/", allow_redirects=False) as r:
            t = await r.text()
            assert r.status == 200 and 'name="password"' not in t, "the password is remembered"
            assert 'href="%s"' % game in t and 'location.replace(game)' in t, "then on to the game"
        async with s.get(URL + "/playnow/blood.zip") as r:
            assert r.status == 200 and await r.read() == data, "the game can download the files"
        async with s.get(URL + "/playnow/") as r:
            t = await r.text()
            assert "Play Blood in this browser" in t and 'href="/files/"' in t, "the same password opens /playnow/"
    print("all playnow tests passed")


asyncio.run(main())
