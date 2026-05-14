import yfinance as yf
import pandas as pd
# import requests
# from io import StringIO

# url = "https://en.wikipedia.org/wiki/List_of_S%26P_500_companies"

# headers = {
#     "User-Agent": (
#         "Mozilla/5.0 (X11; Linux x86_64) "
#         "AppleWebKit/537.36 (KHTML, like Gecko) "
#         "Chrome/124.0 Safari/537.36"
#     )
# }

# response = requests.get(url, headers=headers)
# response.raise_for_status()

# html = StringIO(response.text)

# tables = pd.read_html(html)

# df1 = tables[0]

# tickers = df1["Symbol"].tolist()

# tickers = [ticker.replace(".", "-") for ticker in tickers]

tickers = [
    "GOOGL",  # Google
    "AAPL",   # Apple
    "MSFT",   # Microsoft
    "TSLA",   # Tesla
    "AMZN",   # Amazon
    "META"    # Meta
]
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

frames = []

for ticker in tickers:
    try:
        temp = df[ticker].copy()

        if temp.empty:
            print(f"No data for {ticker}")
            continue

        temp.insert(0, "Ticker", ticker)
        temp.reset_index(inplace=True)

        frames.append(temp)
    except Exception as e:
        print(f"Error with {ticker}: {e}")

final_df = pd.concat(frames, ignore_index=True)

final_df.to_csv("../data/stocks_daily.csv", index=False)

print(final_df.head())