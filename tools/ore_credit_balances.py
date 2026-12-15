"""Owner-provided prepaid balances when the provider API does not expose them."""
import json
from decimal import Decimal

from ore_usage import data_root


def credit_balance(provider):
    path = data_root() / "library/agent_credit_balances.json"
    try:
        balances = json.loads(path.read_text(encoding="utf-8-sig"), parse_float=Decimal)
    except FileNotFoundError:
        return None
    except ValueError as error:
        raise ValueError(f"Invalid JSON in {path}") from error
    if not isinstance(balances, dict):
        raise ValueError(f"{path} must contain an object of USD balances")
    balance = balances.get(provider)
    if balance is None:
        return None
    if type(balance) not in (int, Decimal) or balance < 0:
        raise ValueError(f"{provider} balance in {path} must be a nonnegative USD amount")
    return balance
