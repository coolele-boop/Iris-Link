import os
import paho.mqtt.client as mqtt
import requests
from flask import Flask, request
from dotenv import load_dotenv

# 加载 .env 文件中的环境变量
load_dotenv()

# 从环境变量读取隐私，不要直接写死字符串
TG_BOT_TOKEN = os.getenv("TG_BOT_TOKEN")
TG_CHAT_ID = os.getenv("TG_CHAT_ID")
MQTT_BROKER = os.getenv("MQTT_BROKER", "127.0.0.1")
MQTT_PORT = int(os.getenv("MQTT_PORT", "1883"))

app = Flask(__name__)
mqtt_client = None

def on_message(client, userdata, msg):
    """收到眼镜端音频后的转发逻辑"""
    url = f"https://api.telegram.org/bot{TG_BOT_TOKEN}/sendVoice"
    files = {'voice': ('voice.ogg', msg.payload, 'audio/ogg')}
    try:
        requests.post(url, data={'chat_id': TG_CHAT_ID}, files=files)
    except Exception as e:
        print(f"转发失败: {e}")

@app.route('/tg_webhook', methods=['POST'])
def tg_webhook():
    """收到 OpenClaw (Telegram) 回复后的下发逻辑"""
    data = request.json
    if 'message' in data:
        text = data['message'].get('text', '')
        mqtt_client.publish("glass/download/text", text)
    return "OK", 200

if __name__ == "__main__":
    mqtt_client = mqtt.Client()
    mqtt_client.on_message = on_message
    mqtt_client.connect(MQTT_BROKER, MQTT_PORT, 60)
    mqtt_client.subscribe("glass/upload/audio")
    mqtt_client.loop_start()
    app.run(host='0.0.0.0', port=5000)
