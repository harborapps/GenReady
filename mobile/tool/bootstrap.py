#!/usr/bin/env python3
"""Generate Flutter's platform wrappers reproducibly from checked-in sources."""
import pathlib, plistlib, shutil, subprocess, xml.etree.ElementTree as ET
import struct, zlib
root=pathlib.Path(__file__).resolve().parents[1]
target=root/".generated"
if not target.exists():
    subprocess.run(["flutter","create","--platforms=android,ios","--org","com.harborapps",
                    "--project-name","genready","--no-pub",str(target)],check=True)
if not (target/"android").exists() or not (target/"ios").exists():
    raise SystemExit("Incomplete generated project. Remove mobile/.generated and rerun.")
for folder in ("lib","test"):
    shutil.rmtree(target/folder,ignore_errors=True)
    shutil.copytree(root/folder,target/folder)
shutil.copy2(root/"pubspec.yaml",target/"pubspec.yaml")
android="{http://schemas.android.com/apk/res/android}"
ET.register_namespace("android",android[1:-1])
manifest=target/"android/app/src/main/AndroidManifest.xml"
xml=ET.parse(manifest); r=xml.getroot()
if not any(p.get(android+"name")=="android.permission.INTERNET" for p in r.findall("uses-permission")):
    r.insert(0,ET.Element("uses-permission",{android+"name":"android.permission.INTERNET"}))
app=r.find("application"); app.set(android+"label","GenReady"); app.set(android+"usesCleartextTraffic","true")
xml.write(manifest,encoding="utf-8",xml_declaration=True)
info=target/"ios/Runner/Info.plist"
with info.open("rb") as f: data=plistlib.load(f)
data["CFBundleDisplayName"]="GenReady"
data["NSLocalNetworkUsageDescription"]="Connect directly to your GenReady monitor on your local network."
data["NSAppTransportSecurity"]={"NSAllowsLocalNetworking":True,"NSExceptionDomains":{
    "10.0.0.0/8":{"NSExceptionAllowsInsecureHTTPLoads":True},
    "172.16.0.0/12":{"NSExceptionAllowsInsecureHTTPLoads":True},
    "192.168.0.0/16":{"NSExceptionAllowsInsecureHTTPLoads":True}}}
with info.open("wb") as f: plistlib.dump(data,f)
# Original launcher icon: dark square with green bolt, no third-party assets.
def icon_png(w,h):
    polygon=[(.54,.12),(.24,.55),(.46,.55),(.39,.88),(.77,.42),(.54,.42)]
    def in_poly(x,y):
        inside=False
        for i,(a,b) in enumerate(polygon):
            c,d=polygon[i-1]
            if (b>y)!=(d>y) and x<(c-a)*(y-b)/(d-b)+a: inside=not inside
        return inside
    raw=bytearray()
    for y in range(h):
        raw.append(0)
        for x in range(w):
            raw.extend((101,217,154) if in_poly((x+.5)/w,(y+.5)/h) else (16,24,27))
    def chunk(name,data):
        return struct.pack(">I",len(data))+name+data+struct.pack(">I",zlib.crc32(name+data)&0xffffffff)
    return b"\x89PNG\r\n\x1a\n"+chunk(b"IHDR",struct.pack(">IIBBBBB",w,h,8,2,0,0,0))+chunk(b"IDAT",zlib.compress(raw,9))+chunk(b"IEND",b"")
for p in list((target/"android/app/src/main/res").glob("mipmap-*/ic_launcher.png"))+list((target/"ios/Runner/Assets.xcassets/AppIcon.appiconset").glob("*.png")):
    old=p.read_bytes(); w,h=struct.unpack(">II",old[16:24]); p.write_bytes(icon_png(w,h))
print(f"Generated platform project: {target}")
