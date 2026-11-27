# FLOWSTATE AI backend

This backend sends lyric-writing requests to the OpenAI Responses API. It is the AI engine;
the VST3 itself contains no provider API key.

## Local setup (Windows PowerShell)

Use an adult-managed API account for any paid API access. API usage is billed separately from a ChatGPT subscription.

```powershell
cd Backend
py -3.11 -m venv .venv
.venv\Scripts\activate
pip install -r requirements.txt
$env:OPENAI_API_KEY="YOUR_SECRET_KEY"
$env:FLOWSTATE_MODEL="gpt-6.2-astra"
uvicorn main:app --host 127.0.0.1 --port 8787
```

Keep the key only in the environment. Never commit it, put it in the VST3, or send it in chat.

## API

- `GET http://127.0.0.1:8787/health`
- `POST http://127.0.0.1:8787/v1/suggestions`

Example JSON:

```json
{
  "line": "late night, город не спит",
  "style": "TRAP",
  "language": "RU + EN + MIXED SLANG",
  "count": 6,
  "recent_suggestions": []
}
```

The response contains distinct suggestions, a writing technique label, and a short explanation of the rhyme/sound connection.

## Before public release

This is a local-development backend. Before deploying it publicly, add user authentication, rate limiting, quotas, abuse prevention, secure secret management, persistent logging with privacy controls, and a cost confirmation flow. Restrict CORS to the actual app origin.
