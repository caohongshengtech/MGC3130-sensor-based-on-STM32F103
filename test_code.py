import asyncio
import sys
from bleak import BleakScanner, BleakClient
import time
import keyboard
import re


class GestureKeyboardController:
    def __init__(self):
        self.devices = []
        # 手势映射 - 上下对调
        self.gesture_map = {
            "East->West": "left",  # 右滑 -> 左箭头
            "West->East": "right",  # 左滑 -> 右箭头
            "South->North": "down",  # 下滑 -> 下箭头
            "North->South": "up",  # 上滑 -> 上箭头
        }
        # 防止重复触发 - 只依赖冷却时间
        self.last_time = 0
        self.cooldown = 0.2  # 冷却时间(秒) - 调短一点

    async def scan_ble_devices(self):
        """扫描BLE设备"""
        print("扫描BLE设备...")
        devices = await BleakScanner.discover(timeout=5.0)
        return devices

    def send_key(self, direction):
        """发送键盘按键"""
        try:
            keyboard.press(direction)
            time.sleep(0.05)
            keyboard.release(direction)
            print(f"⌨️  按下: {direction.upper()} 键")
        except Exception as e:
            print(f"按键错误: {e}")

    def clean_text(self, text):
        """强力清理文本"""
        cleaned = ''.join(ch for ch in text if ch.isprintable() and ch != ' ')
        cleaned = re.sub(r'[\x00-\x1f\x7f-\x9f]', '', cleaned)
        cleaned = ''.join(cleaned.split())
        return cleaned.strip()

    def parse_gesture(self, text):
        """解析手势"""
        cleaned = self.clean_text(text)

        if not cleaned or "Flick" not in cleaned:
            return None

        for pattern, direction in self.gesture_map.items():
            if pattern in cleaned:
                return direction

        direction_keywords = {
            'West': 'left',
            'East': 'right',
            'North': 'up',
            'South': 'down'
        }

        for keyword, direction in direction_keywords.items():
            if keyword in cleaned:
                return direction

        return None

    async def connect_ble(self, device):
        """连接BLE设备"""
        print(f"\n连接到 {device.name}...")
        print("🎮 手势控制已启动!")
        print("  右滑 -> →  |  左滑 -> ←")
        print("  上滑 -> ↑  |  下滑 -> ↓")
        print("  按 Ctrl+C 退出\n")

        def callback(sender, data):
            try:
                raw_text = data.decode('utf-8', errors='ignore')
                text = raw_text.strip()

                if not text:
                    return

                if "Flick" in text:
                    # 只检查冷却时间
                    current_time = time.time()
                    if current_time - self.last_time < self.cooldown:
                        return

                    direction = self.parse_gesture(text)

                    if direction:
                        # 直接发送按键，不检查是否重复
                        self.send_key(direction)
                        self.last_time = current_time
                    else:
                        cleaned = self.clean_text(text)
                        print(f"⚠️  未识别手势: '{text}' -> 清理后: '{cleaned}'")
                else:
                    print(f"📨 收到: {text}")

            except Exception as e:
                print(f"处理数据错误: {e}")

        try:
            async with BleakClient(device.address) as client:
                print("✓ 已连接")

                subscribed = False
                for service in client.services:
                    for char in service.characteristics:
                        if "notify" in char.properties:
                            await client.start_notify(char.uuid, callback)
                            print(f"✓ 已订阅: {char.uuid}")
                            subscribed = True

                if not subscribed:
                    print("⚠️  未找到通知特征")
                    for service in client.services:
                        for char in service.characteristics:
                            if "read" in char.properties:
                                try:
                                    data = await client.read_gatt_char(char.uuid)
                                    callback(char.uuid, data)
                                except:
                                    pass

                print("\n🟢 等待手势输入...\n")
                while True:
                    await asyncio.sleep(0.5)

        except Exception as e:
            print(f"BLE错误: {e}")

    async def main_loop(self):
        """主循环"""
        ble_devices = await self.scan_ble_devices()

        if ble_devices:
            print("\n=== BLE设备 ===")
            for i, d in enumerate(ble_devices):
                name = d.name if d.name else "Unknown"
                print(f"{i + 1}. {name} - {d.address}")
        else:
            print("未找到BLE设备")
            return

        if ble_devices:
            try:
                choice = int(input("\n选择设备编号: ")) - 1
                if 0 <= choice < len(ble_devices):
                    device = ble_devices[choice]
                    await self.connect_ble(device)
                    return
            except ValueError:
                pass

        print("❌ 未选择有效设备")


if __name__ == "__main__":
    print("=" * 50)
    print("🎮 手势控制键盘 - 上下左右")
    print("=" * 50)

    controller = GestureKeyboardController()
    try:
        asyncio.run(controller.main_loop())
    except KeyboardInterrupt:
        print("\n\n👋 程序已退出")
    except Exception as e:
        print(f"\n❌ 错误: {e}")