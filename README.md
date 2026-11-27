# FLOWSTATE — AI Lyric Assistant for FL Studio

A JUCE-based VST3/Standalone starter project. The first milestone provides a working plugin shell, a dark/red UI, style/language selectors, a local suggestion fallback and copy-to-clipboard.

## Current status

- [x] JUCE plugin project structure
- [x] VST3 + Standalone CMake targets
- [x] Dark/red FLOWSTATE interface
- [x] Line input, style and language selectors
- [x] Local fallback suggestions
- [x] Copy suggestions
- [ ] Real phonetic rhyme engine (syllables, stress, sound similarity)
- [ ] Cloud API integration through companion backend
- [ ] Saved favourites and user dictionary
- [ ] FL Studio installation and host testing

**Important:** Hybrid is currently a UI/architecture selection with local fallback. Cloud generation is not connected yet. Do not put an AI provider API key inside the plugin binary. The intended design is VST3 → FLOWSTATE backend → AI provider, with secrets stored only on the backend.

## Requirements

- CMake 3.22+
- Git
- C++17 compiler (Visual Studio 2022 on Windows, Xcode on macOS, GCC/Clang on Linux)
- Internet for the first configure/build, because CMake fetches JUCE 8.0.6

## Build

```bash
git clone https://github.com/YOUR-ACCOUNT/FLOWSTATE.git
cd FLOWSTATE
cmake -S . -B build
cmake --build build --config Release
```

The VST3 bundle is produced under the build tree, typically:
- Windows: `build/FLOWSTATE_artefacts/Release/VST3/FLOWSTATE.vst3`
- macOS/Linux: `build/FLOWSTATE_artefacts/Release/VST3/FLOWSTATE.vst3`

Exact paths can vary by generator and platform. Open the VST3 in FL Studio via its plugin manager after copying/installing it to the appropriate VST3 location.

## GitHub

Create an empty GitHub repository named `FLOWSTATE`, then:

```bash
git init
git add .
git commit -m "Initial FLOWSTATE VST3 scaffold"
git branch -M main
git remote add origin https://github.com/YOUR-ACCOUNT/FLOWSTATE.git
git push -u origin main
```

## Product architecture

- **Plugin (C++/JUCE):** UI, text input, result presentation, clipboard.
- **Local engine:** immediate fallback suggestions and, later, local phonetic/dictionary matching.
- **Cloud backend:** authenticated API proxy; provider keys stay server-side.
- **Hybrid policy:** try cloud when configured and online; fall back to local suggestions when offline or unavailable.

## Notes

This plugin is a writing assistant, not an audio processor. It passes audio through unchanged and does not alter the project audio.


## Build automatically on GitHub (Windows / FL Studio 2025)

A GitHub Actions workflow is included at `.github/workflows/build-windows.yml`.
After pushing the repository to GitHub:

1. Open the repository's **Actions** tab.
2. Select **Build FLOWSTATE VST3**.
3. Run it with **Run workflow**, or push a commit to `main`.
4. When the run finishes, download the `FLOWSTATE-VST3-Windows-x64` artifact.

The workflow builds the VST3 bundle on a Windows 2022 runner. This is a build artifact, not an installer. Install the `.vst3` bundle in a VST3 plugin location and rescan plugins in FL Studio 2025.

The GitHub runner can compile the plugin, but FL Studio host compatibility still needs a real test in FL Studio 2025 on a Windows machine.


## Real AI lyric generation — v0.2.0

The previous `LyricEngine.cpp` contained four hardcoded sample lines. Those were demo placeholders, not AI. They have been removed.

The plugin now sends the artist's line, style, and language mode to the local FLOWSTATE backend at `http://127.0.0.1:8787/v1/suggestions`. The backend calls the OpenAI Responses API and returns varied suggestions with a technique label and a short rhyme explanation. The prompt explicitly discourages generic endings, repeated structures, and simply appending a phrase to the input.

### Start the AI backend (Windows PowerShell)

Use an adult-managed API account for any paid API access. API usage is separate from a ChatGPT subscription.

```powershell
cd Backend
py -3.11 -m venv .venv
.venv\Scripts\activate
pip install -r requirements.txt
$env:OPENAI_API_KEY="YOUR_SECRET_KEY"
$env:FLOWSTATE_MODEL="gpt-6.2-astra"
uvicorn main:app --host 127.0.0.1 --port 8787
```

Then open FL Studio and load FLOWSTATE. Keep the backend terminal running while using the plugin.

Never put the API key in GitHub, the plugin binary, screenshots, or chat. The `.env.example` is only a template and contains no real key.

### Current limitations

- Cloud AI mode is connected to the backend protocol, but a real end-to-end request still requires a valid API key and a live test.
- Local mode is explicitly marked as not implemented; it no longer pretends that fixed sample phrases are AI.
- The backend is for local development. Public release needs authentication, rate limits, usage quotas, privacy controls, and secure hosting.
- The plugin build and FL Studio 2025 host compatibility must be re-tested after these source changes.
