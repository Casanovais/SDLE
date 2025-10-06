import requests
from rich.console import Console
from rich.table import Table
from rich.live import Live
from rich.panel import Panel
from rich.text import Text
import time
from collections import deque

console = Console()

# Config
API_URL = "https://api.coingecko.com/api/v3/coins/markets"
CRYPTO_IDS = ["bitcoin", "ethereum", "cardano"]
VS_CURRENCY = "usd"
UPDATE_INTERVAL = 5  # seconds
MAX_HISTORY = 10  # Number of points to show in mini chart

# Keep track of recent prices for sparkline
price_history = {crypto: deque(maxlen=MAX_HISTORY) for crypto in CRYPTO_IDS}

def fetch_prices():
    try:
        response = requests.get(API_URL, params={
            "vs_currency": VS_CURRENCY,
            "ids": ",".join(CRYPTO_IDS),
            "order": "market_cap_desc",
            "per_page": len(CRYPTO_IDS),
            "page": 1,
            "sparkline": False,
            "price_change_percentage": "24h"
        }, timeout=5)
        response.raise_for_status()
        return response.json()
    except requests.RequestException as e:
        return [{"error": str(e)}]

def build_table(data):
    table = Table(title="💰 Crypto Dashboard", expand=True)
    table.add_column("Currency", style="cyan", no_wrap=True)
    table.add_column(f"Price ({VS_CURRENCY.upper()})", style="green")
    table.add_column("24h Change", style="magenta")
    table.add_column("24h Volume", style="yellow")
    table.add_column("Trend", style="white")

    if "error" in data[0]:
        table.add_row("Error", data[0]["error"], "", "", "")
    else:
        for coin in data:
            crypto = coin['id']
            price = coin['current_price']
            change_24h = coin.get('price_change_percentage_24h', 0.0)
            volume_24h = coin.get('total_volume', 0.0)

            # Add price to history
            price_history[crypto].append(price)

            # Color price depending on last price change
            if len(price_history[crypto]) > 1:
                if price > price_history[crypto][-2]:
                    price_text = Text(f"{price:.2f}", style="bold green")
                elif price < price_history[crypto][-2]:
                    price_text = Text(f"{price:.2f}", style="bold red")
                else:
                    price_text = Text(f"{price:.2f}", style="yellow")
            else:
                price_text = Text(f"{price:.2f}", style="white")

            # Color 24h change
            if change_24h is not None:
                if change_24h > 0:
                    change_text = Text(f"+{change_24h:.2f}%", style="green")
                elif change_24h < 0:
                    change_text = Text(f"{change_24h:.2f}%", style="red")
                else:
                    change_text = Text(f"{change_24h:.2f}%", style="yellow")
            else:
                change_text = Text("N/A", style="yellow")

            # Format volume nicely
            volume_text = f"${volume_24h:,.0f}"

            # Mini trend chart
            min_p = min(price_history[crypto])
            max_p = max(price_history[crypto])
            sparkline = "".join(
                "▁▂▃▄▅▆▇█"[min(int((p - min_p) / (max_p - min_p + 1e-6) * 7), 7)]
                for p in price_history[crypto]
            )

            table.add_row(crypto.capitalize(), price_text, change_text, volume_text, sparkline)

    return table

with Live(refresh_per_second=1, console=console) as live:
    while True:
        data = fetch_prices()
        table = build_table(data)
        live.update(Panel(table, title="📊 Crypto Dashboard"))
        time.sleep(UPDATE_INTERVAL)
