import requests

API_KEY = "297c5614e23543b266e60cba49fe18ea"
cidade = "belem"
url = f"http://api.openweathermap.org/data/2.5/forecast?q={cidade}&appid={API_KEY}&units=metric&lang=pt_br"

res = requests.get(url)
dados = res.json()

vai_chover = False

for previsao in dados["list"]:
    if "rain" in previsao:
        vai_chover = True
        break

if vai_chover:
    print("CHUVA")
else:
    print("SEM_CHUVA")