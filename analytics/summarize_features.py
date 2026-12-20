import csv
import sys


def summarize_csv(path: str) -> None:
    with open(path, newline="", encoding="utf-8") as fh:
        rows = list(csv.DictReader(fh))
    print(f"Total ONUs evaluated: {len(rows)}")
    high_risk = [r for r in rows if float(r["risk_score"]) >= 0.40]
    print(f"High-risk ONUs (>= 0.40): {len(high_risk)}")
    for r in high_risk:
        print(f" - {r['onu_serial']}: {r['root_cause']} (score={r['risk_score']})")


if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python summarize_features.py <features.csv>")
        sys.exit(1)
    summarize_csv(sys.argv[1])
