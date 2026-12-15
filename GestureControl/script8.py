import asyncio
import sys
import time
import re
import ctypes

from bleak import BleakScanner, BleakClient
import keyboard


# ---------- 系统音量键（无 COM 依赖） ----------
VK_VOLUME_UP = 0xAF
VK_VOLUME_DOWN = 0xAE
_user32 = ctypes.windll.user32


def vol_tap(up=True):
    """发一次系统音量键（约 2%）"""
    vk = VK_VOLUME_UP if up else VK_VOLUME_DOWN
    _user32.keybd_event(vk, 0, 0, 0)
    _user32.keybd_event(vk, 0, 2, 0)


class GestureKeyboardController:
    def __init__(self):
        self.gesture_map = {
            "West->East": "right",
            "East->West": "left",
            "South->North": "down",
            "North->South": "up",
            "W->E": "right",
            "E->W": "left",
            "S->N": "down",
            "N->S": "up",
        }

        # 手势冷却
        self.last_time = 0
        self.cooldown = 0.2

        # 拨轮状态
        self.prev_angle = None
        self.wheel_cooldown = 0.01
        self.last_wheel_time = 0

        # ===== 音量累加器 =====
        # 每格约 11.25°；系统音量键一步约 2%
        # 攒够 ACCUM_THRESHOLD 格才发一次 → 等效步进 = 2% / 阈值
        self.wheel_accum = 0
        self.ACCUM_THRESHOLD = 4      # ← 调这个数字控制步进大小

    # ---------------- 手势 ----------------
    def clean_text(self, text):
        cleaned = ''.join(ch for ch in text if ch.isprintable() and ch != ' ')
        cleaned = re.sub(r'[\x00-\x1f\x7f-\x9f]', '', cleaned)
        return cleaned.strip()

    def send_key(self, direction):
        try:
            keyboard.press(direction)
            time.sleep(0.05)
            keyboard.release(direction)
            print(f"[KEY] {direction.upper()}")
        except Exception as e:
            print(f"key error: {e}")

    def parse_gesture(self, text):
        cleaned = self.clean_text(text)
        if not cleaned or "Flick" not in cleaned:
            return None
        for pattern, direction in sorted(self.gesture_map.items(),
                                         key=lambda x: -len(x[0])):
            if pattern in cleaned:
                return direction
        return None

    # ---------------- 拨轮 → 音量 ----------------
    def on_wheel(self, angle):
        now = time.time()
        if now - self.last_wheel_time < self.wheel_cooldown:
            return
        self.last_wheel_time = now

        if self.prev_angle is None:
            self.prev_angle = angle
            return

        # 增量（处理 31→0 回绕）
        delta = angle - self.prev_angle
        if delta > 16:
            delta -= 32
        elif delta < -16:
            delta += 32
        self.prev_angle = angle

        if delta == 0:
            return

        # ===== 累加器核心逻辑 =====
        self.wheel_accum += delta

        taps = 0
        while abs(self.wheel_accum) >= self.ACCUM_THRESHOLD:
            up = self.wheel_accum > 0
            vol_tap(up=up)
            self.wheel_accum += -self.ACCUM_THRESHOLD if up else self.ACCUM_THRESHOLD
            taps += 1

        if taps:
            arrow = "^" if delta > 0 else "v"
            print(f"[VOL] {arrow} {taps} tap  (accum={self.wheel_accum:+d})")

    # ---------------- BLE ----------------
    async def scan_ble_devices(self):
        print("Scanning BLE devices...")
        return await BleakScanner.discover(timeout=5.0)

    async def connect_ble(self, device):
        print(f"\nConnecting to {device.name} ...")

        step_pct = 2.0 / self.ACCUM_THRESHOLD
        print("\n>>> Gesture + Wheel Volume started <<<")
        print("  Flick W->E : RIGHT")
        print("  Flick E->W : LEFT")
        print("  Flick S->N : DOWN")
        print("  Flick N->S : UP")
        print("  Wheel CW   : Volume UP")
        print("  Wheel CCW  : Volume DOWN")
        print(f"  Step       : ~{step_pct:.2f}% per cell "
              f"(1 tap per {self.ACCUM_THRESHOLD} cells)")
        print("  Press Ctrl+C to quit\n")

        def callback(sender, data):
            try:
                text = data.decode('utf-8', errors='ignore').strip()
                if not text:
                    return

                # ---- 拨轮 ----
                m = re.search(r'\[WHEEL\]\s*(\d+)', text)
                if m:
                    angle = int(m.group(1))
                    if 0 <= angle <= 31:
                        self.on_wheel(angle)
                    return

                # ---- 手势 ----
                if "Flick" in text:
                    now = time.time()
                    if now - self.last_time < self.cooldown:
                        return
                    direction = self.parse_gesture(text)
                    if direction:
                        self.send_key(direction)
                        self.last_time = now
                    else:
                        print(f"[WARN] unknown gesture: '{text}'")
                    return

            except Exception as e:
                print(f"callback error: {e}")

        try:
            async with BleakClient(device.address) as client:
                print("Connected")

                subscribed = False
                for service in client.services:
                    for char in service.characteristics:
                        if "notify" in char.properties:
                            await client.start_notify(char.uuid, callback)
                            print(f"Subscribed: {char.uuid}")
                            subscribed = True

                if not subscribed:
                    print("WARNING: no notify characteristic found")

                print("\nWaiting for input...\n")
                while True:
                    await asyncio.sleep(0.5)

        except Exception as e:
            print(f"BLE error: {e}")

    async def main_loop(self):
        devices = await self.scan_ble_devices()

        if not devices:
            print("No BLE device found")
            return

        print("\n=== BLE devices ===")
        for i, d in enumerate(devices):
            name = d.name if d.name else "Unknown"
            print(f"{i + 1}. {name} - {d.address}")

        try:
            choice = int(input("\nSelect device number: ")) - 1
            if 0 <= choice < len(devices):
                await self.connect_ble(devices[choice])
                return
        except ValueError:
            pass

        print("[ERR] invalid selection")


if __name__ == "__main__":
    if sys.platform == 'win32':
        asyncio.set_event_loop_policy(asyncio.WindowsSelectorEventLoopPolicy())

    print("=" * 50)
    print("Gesture + Wheel Volume Controller")
    print("=" * 50)

    controller = GestureKeyboardController()
    try:
        asyncio.run(controller.main_loop())
    except KeyboardInterrupt:
        print("\n\nBye")
    except Exception as e:
        print(f"\n[ERR] {e}")