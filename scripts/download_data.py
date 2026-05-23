import yfinance as yf
import struct
from pathlib import Path

BASE_DIR = Path(__file__).resolve().parent
DATA_DIR = BASE_DIR.parent / "data"

DATA_DIR.mkdir(parents=True, exist_ok=True)

output_file = DATA_DIR / "stocks.bin"

import requests
from io import StringIO
import pandas as pd

url = "https://en.wikipedia.org/wiki/List_of_S%26P_500_companies"

headers = {
    "User-Agent": (
        "Mozilla/5.0 (X11; Linux x86_64) "
        "AppleWebKit/537.36 (KHTML, like Gecko) "
        "Chrome/124.0 Safari/537.36"
    )
}

response = requests.get(url, headers=headers)
response.raise_for_status()

html = StringIO(response.text)

tables = pd.read_html(html)

df1 = tables[0]

tickers = df1["Symbol"].tolist()

tickers = [ticker.replace(".", "-") for ticker in tickers]

# tickers = [   # short list for testing
#     "GOOGL",  # Google
#     "AAPL",   # Apple
#     "MSFT",   # Microsoft
#     "TSLA",   # Tesla
#     "AMZN",   # Amazon
#     "META"    # Meta
# ]
print(f"Number of companies: {len(tickers)}")

df = yf.download(
    tickers=tickers,
    start="2000-01-01",
    interval="1d",
    group_by="ticker",
    auto_adjust=False,
    threads=True,
    progress=True
)

# ticker -> id
unique_tickers = sorted(tickers)

ticker_to_id = {
    ticker: i
    for i, ticker in enumerate(unique_tickers)
}

with open(output_file, "wb") as f:

    for ticker in tickers:

        try:
            temp = df[ticker].copy()

            temp = temp.dropna(subset=["Close"])
            temp = temp[["Open", "High", "Low", "Close", "Volume"]]

            if temp.empty:
                print(f"No data for {ticker}")
                continue

            for row in temp.itertuples():

                # YYYYMMDD int
                date_int = int(row.Index.strftime("%Y%m%d"))

                packed = struct.pack(
                    "<H I f f f f Q",
                    ticker_to_id[ticker],
                    date_int,
                    float(row.Open),
                    float(row.High),
                    float(row.Low),
                    float(row.Close),
                    int(row.Volume)
                )

                f.write(packed)

        except Exception as e:
            print(f"Error with {ticker}: {e}")

print(f"Saved binary file: {output_file}")

metadata_file = DATA_DIR / "ticker_ids.csv"

with open(metadata_file, "w") as f:

    f.write("id,ticker\n")

    for ticker, ticker_id in ticker_to_id.items():
        f.write(f"{ticker_id},{ticker}\n")

print(f"Saved ticker metadata: {metadata_file}")

print(f"Total ticker ids: {len(ticker_to_id)}")