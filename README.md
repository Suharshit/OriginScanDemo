# tinykv

A tiny `key = value` config parser in C, used as the **demo repository for
[OriginScan](https://github.com/Suharshit/OriginScan)**.

Every pull request here is reviewed by the OriginScan GitHub Action
(`.github/workflows/originscan.yml`). The bot:

1. finds the C functions the pull request changes;
2. works out who wrote each one, an AI assistant (for example a
   `Co-authored-by: Copilot` trailer) or a person;
3. checks each function for security bugs, reading more of the code only when its
   three runs disagree;
4. posts one comment on the pull request and sends the result to the
   [OriginScan dashboard](https://originscan-dashboard.vercel.app).

Demo pull requests may contain deliberately vulnerable code. Do not use this library
in real software.

```sh
make test
```

MIT licence.
