import tkinter as tk
from tkinter import ttk
from PIL import Image, ImageTk
import paho.mqtt.client as mqtt
import io
import struct
from datetime import datetime

BROKER_ADDRESS = "localhost"
TOPIC = "frame"
WIDTH = 1600
HEIGHT = 1200
EXPECTED_BYTES = WIDTH * HEIGHT * 2

class MQTTImageViewer:
    def __init__(self, root):
        self.root = root
        self.root.title("MQTT Image Viewer")
        self.root.geometry("800x600")
        self.root.minsize(400, 300)
        self.root.bind("<Configure>", self.on_resize)

        self.original_image = None

        self.canvas = tk.Canvas(root, bg="black")
        self.canvas.pack(fill=tk.BOTH, expand=True)

        self.disconnect_button = ttk.Button(root, text="Отключиться", command=self.disconnect)
        self.disconnect_button.pack(pady=(10, 5))

        self.status_label = tk.Label(
            self.root,
            text="Не было обнаружено движение с момента запуска приложения",
            fg="gray"
        )
        self.status_label.pack(pady=(0, 10))

        self.client = mqtt.Client(protocol=mqtt.MQTTv311)
        self.client.on_connect = self.on_connect
        self.client.on_message = self.on_message

        print("[INFO] Подключаемся к брокеру...")
        self.client.connect(BROKER_ADDRESS)
        self.client.loop_start()

    def on_connect(self, client, userdata, flags, rc):
        print(f"[INFO] Подключено к брокеру с кодом результата {rc}")
        client.subscribe(TOPIC)

    def on_message(self, client, userdata, msg):
        print(f"[INFO] Получено сообщение: {len(msg.payload)} байт")
        if len(msg.payload) < EXPECTED_BYTES:
            print(f"[WARN] Недостаточно данных: {len(msg.payload)} < {EXPECTED_BYTES}")
            return

        data = msg.payload[:EXPECTED_BYTES]
        try:
            img = Image.new("RGB", (WIDTH, HEIGHT))
            pixels = img.load()
            for y in range(HEIGHT):
                for x in range(WIDTH):
                    i = (y * WIDTH + x) * 2
                    if i + 1 >= len(data):
                        break
                    pixel = struct.unpack('>H', data[i:i+2])[0]
                    r = ((pixel >> 11) & 0x1F) << 3
                    g = ((pixel >> 5) & 0x3F) << 2
                    b = (pixel & 0x1F) << 3
                    pixels[x, y] = (r, g, b)
            self.original_image = img
            self.update_canvas_image()

            now = datetime.now().strftime("%d.%m.%Y %H:%M:%S")
            self.status_label.config(text=f"Последнее движение: {now}", fg="black")
        except Exception as e:
            print(f"[ERROR] Ошибка декодирования: {e}")

    def update_canvas_image(self):
        if self.original_image is None:
            return

        canvas_width = self.canvas.winfo_width()
        canvas_height = self.canvas.winfo_height()

        aspect_ratio = WIDTH / HEIGHT
        new_width = canvas_width
        new_height = int(canvas_width / aspect_ratio)

        if new_height > canvas_height:
            new_height = canvas_height
            new_width = int(canvas_height * aspect_ratio)

        resized_image = self.original_image.resize((new_width, new_height), Image.BILINEAR)
        self.tk_image = ImageTk.PhotoImage(resized_image)
        self.canvas.delete("all")
        self.canvas.create_image(canvas_width // 2, canvas_height // 2, image=self.tk_image, anchor=tk.CENTER)

    def on_resize(self, event):
        self.update_canvas_image()

    def disconnect(self):
        print("[INFO] Отключение от брокера...")
        self.client.loop_stop()
        self.client.disconnect()
        self.root.quit()

if __name__ == "__main__":
    root = tk.Tk()
    app = MQTTImageViewer(root)
    root.mainloop()
