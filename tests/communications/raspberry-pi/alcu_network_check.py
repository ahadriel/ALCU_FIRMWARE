#!/usr/bin/env python3
"""Check Raspberry Pi HTTP reachability to an ESP32 running WLED.

Usage: python3 alcu_network_check.py http://ESP32_IP
Uses only Python's standard library.
"""
import json
import sys
import urllib.error
import urllib.request

if len(sys.argv) != 2:
    print("Usage: python3 alcu_network_check.py http://ESP32_IP")
    raise SystemExit(2)

base = sys.argv[1].rstrip("/")
url = base + "/json/info"
print(f"Checking ESP32 endpoint: {url}")

try:
    request = urllib.request.Request(
        url, headers={"User-Agent": "ALCU-Pi-Diagnostic/1.0"}
    )
    with urllib.request.urlopen(request, timeout=5) as response:
        payload = json.loads(response.read().decode("utf-8"))
        print("PASS: Raspberry Pi reached the ESP32.")
        print("Name:", payload.get("name", "(not reported)"))
        print("Version:", payload.get("ver", "(not reported)"))
        print("LED count:", payload.get("leds", {}).get("count", "(not reported)"))
except (urllib.error.URLError, TimeoutError, ValueError) as exc:
    print("FAIL: Could not get a valid WLED response:", exc)
    raise SystemExit(1)
