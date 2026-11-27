import json
import os
from typing import Literal

from fastapi import FastAPI, HTTPException
from fastapi.middleware.cors import CORSMiddleware
from openai import OpenAI
from pydantic import BaseModel, Field

app = FastAPI(title="FLOWSTATE AI Backend", version="0.2.0")

# Local development only. Restrict origins and add authentication before hosting publicly.
app.add_middleware(
    CORSMiddleware,
    allow_origins=["http://127.0.0.1", "http://localhost"],
    allow_credentials=False,
    allow_methods=["GET", "POST"],
    allow_headers=["Content-Type"],
)


class SuggestionRequest(BaseModel):
    line: str = Field(min_length=2, max_length=500)
    style: Literal["TRAP", "DRILL", "CLOUD RAP", "BOOM BAP"] = "TRAP"
    language: Literal["RU + EN + MIXED SLANG", "RUSSIAN", "ENGLISH"] = "RU + EN + MIXED SLANG"
    count: int = Field(default=6, ge=3, le=8)
    recent_suggestions: list[str] = Field(default_factory=list, max_length=20)


class Suggestion(BaseModel):
    text: str
    technique: str
    rhyme_note: str


class SuggestionResponse(BaseModel):
    suggestions: list[Suggestion]
    model: str


SYSTEM_INSTRUCTIONS = """
You are FLOWSTATE, a skilled songwriting collaborator for rap and contemporary music.
Your job is to help the artist write original lines, not to complete a song in a generic way.

Rules:
- Understand the meaning, mood, point of view, and imagery of the artist's input before writing.
- Do NOT merely append a stock ending to the original line.
- Do NOT repeat the input line as the start of every suggestion.
- Produce genuinely different continuations, angles, internal rhymes, multisyllabic slant rhymes,
  sound patterns, wordplay, and unexpected but natural associations.
- Avoid cliché filler such as "город запомнит мой след", "мой голос громче стен",
  "между строк оставляю ответ", and other generic motivational endings.
- Match the selected style without caricaturing a dialect or forcing slang.
- For mixed language, code-switch naturally only where it improves rhythm or meaning.
- Keep every suggestion performable: natural phrasing, plausible breath length, and a clear cadence.
- Do not imitate a named living artist. If a user names one, translate the request into broad traits.
- Never claim a perfect rhyme when it is only a slant rhyme. Explain the sound connection briefly.
- Avoid repeating any item in the recent_suggestions list.
- Return only valid JSON with this shape:
  {"suggestions":[{"text":"...","technique":"...","rhyme_note":"..."}]}
"""


@app.get("/health")
def health():
    return {"ok": True, "service": "FLOWSTATE", "ai_configured": bool(os.getenv("OPENAI_API_KEY"))}


@app.post("/v1/suggestions", response_model=SuggestionResponse)
def create_suggestions(request: SuggestionRequest):
    api_key = os.getenv("OPENAI_API_KEY")
    if not api_key:
        raise HTTPException(
            status_code=503,
            detail="AI backend is not configured. Set OPENAI_API_KEY on this computer.",
        )

    model = os.getenv("FLOWSTATE_MODEL", "gpt-6.2-astra")
    client = OpenAI(api_key=api_key)

    user_input = {
        "artist_line": request.line,
        "style": request.style,
        "language_mode": request.language,
        "number_of_suggestions": request.count,
        "recent_suggestions_to_avoid": request.recent_suggestions,
        "task": (
            "Generate varied, context-aware next-line ideas. Include a mix of "
            "multisyllabic/slant rhyme, internal rhyme, wordplay, and fresh imagery. "
            "Do not force every line to rhyme with the same final word."
        ),
    }

    try:
        response = client.responses.create(
            model=model,
            instructions=SYSTEM_INSTRUCTIONS,
            input=json.dumps(user_input, ensure_ascii=False),
        )
        raw = response.output_text.strip()
        # Tolerate a model wrapping JSON in a markdown fence.
        if raw.startswith("```"):
            raw = raw.split("\n", 1)[1].rsplit("```", 1)[0].strip()
        data = json.loads(raw)
        items = data.get("suggestions", [])
        if not isinstance(items, list) or not items:
            raise ValueError("The model returned no suggestions.")

        clean = []
        seen = set()
        recent = {x.casefold().strip() for x in request.recent_suggestions}
        for item in items:
            text = str(item.get("text", "")).strip()
            if not text or text.casefold() in seen or text.casefold() in recent:
                continue
            seen.add(text.casefold())
            clean.append(Suggestion(
                text=text,
                technique=str(item.get("technique", "FLOW")),
                rhyme_note=str(item.get("rhyme_note", "")),
            ))
        if not clean:
            raise ValueError("The model returned only duplicate or empty suggestions.")

        return SuggestionResponse(suggestions=clean[:request.count], model=model)
    except HTTPException:
        raise
    except Exception as exc:
        # Do not expose provider secrets or raw request headers.
        raise HTTPException(status_code=502, detail=f"AI generation failed: {type(exc).__name__}") from exc
