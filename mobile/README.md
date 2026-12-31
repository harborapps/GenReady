# GenReady Connect — phone app

Flutter source for Android and iOS. The phone connects directly to the user's genset ESP32 via Wi-Fi. There is no cloud account, external runtime server, or Internet dependency for observation or requests. Both source and mode are clearly labeled.

## Build Android
Install Flutter 3.29.3, Android SDK and JDK 17; verify `flutter doctor`. From repository root:
```sh
python3 mobile/tool/bootstrap.py
cd mobile/.generated
flutter pub get
flutter test
flutter build apk --debug
```
The APK is `build/app/outputs/flutter-apk/app-debug.apk`. GitHub Actions is configured to build and upload a debug APK artifact. Install only a verified artifact from this repository; debug builds are for bench development, not production distribution. The application is not yet published on Google Play or the App Store.

For iOS, run the same bootstrap on a Mac with Xcode, then configure Apple signing and use `flutter run` on a paired iPhone. iOS network permissions and ATS settings are generated; grant Local Network access when prompted. The iOS build/device behavior is not yet verified. iOS 17+ local IP ATS exceptions are provisional; validate against Apple’s current ATS documentation before distribution. See [local network privacy](https://developer.apple.com/documentation/bundleresources/information-property-list/nslocalnetworkusagedescription) and [ATS local networking](https://developer.apple.com/documentation/bundleresources/information-property-list/nsapptransportsecurity/nsallowslocalnetworking).

## Connect
- Connect both the phone and genset ESP32 to the same dedicated trusted Wi-Fi LAN.
- In Settings, enter the genset's IPv4 address and optional port, e.g. `192.168.1.50`. Use a router DHCP reservation. Private IPv4 only; no DNS/public hosts or redirections. The address is saved on-device; the optional command token is **session-only**.
- Preview works without any genset; it uses illustrative telemetry and cannot send commands.
- Status refreshes approximately every 2 seconds while foregrounded; unavailable or failed readings are removed, not treated as healthy. The raw-data section includes every current and additional JSON field.
- On a configured **demo firmware only**, enter the matching random command token in Settings. Start / Stop / Exercise requests require explicit confirmation and fresh controller-reported state. A timeout does not prove the request failed; check status before attempting anything else.
- Real hardware mode rejects all commands, even with a valid token. The app does not switch utility power or control fuel, ignition or starter circuits.

No remote notifications, cloud monitoring, background live alerts or automatic equipment control are implemented. The prototype HTTP link is unencrypted and unsuitable for untrusted networks; never port-forward. The mobile client performs no logins to external servers.
