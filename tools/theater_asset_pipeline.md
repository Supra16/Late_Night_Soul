# Theater sprite drafting

This tool makes reference crops and prompts for six individual theater assets.
With `--generate`, it sends the full reference and each crop to Google's Gemini
API, one potentially billable image request per asset. Check the current model
availability, pricing, and your Google account's quota before generating.
Do not paste an API key into chat or add it to a file or Git.

The output is a set of **draft images**, not a finished tileset or ROM. An image
model may ignore pixel-grid, palette, transparency, or sprite-size instructions.
The report records basic properties but does not certify GBA compatibility.
Review, edit, resize without smoothing, assign palettes, assemble metatiles and
collision data, and test the map in-game before importing anything.

## Windows PowerShell

Install dependencies:

```powershell
python -m pip install -U Pillow google-genai
```

Prepare all crops and prompts locally with **no API calls**:

```powershell
python "C:\Users\supra\workspace\nihaal-pokemon-demo\tools\theater_asset_pipeline.py"
```

To generate a single draft, enter your key privately into the current PowerShell
session (it won't appear in the command history), then run:

```powershell
$secureKey = Read-Host "Gemini API key" -AsSecureString
$credential = [System.Management.Automation.PSCredential]::new("gemini", $secureKey)
$env:GEMINI_API_KEY = $credential.GetNetworkCredential().Password
python "C:\Users\supra\workspace\nihaal-pokemon-demo\tools\theater_asset_pipeline.py" --generate --asset carpet
Remove-Item Env:GEMINI_API_KEY
```

The reference image is uploaded to Google when `--generate` is used. Outputs
are saved in a new timestamped directory under
`Desktop\Pokemon Late Night Soul\theater-sprite-work`, outside the repository.
Repeat `--asset` to choose more assets, or omit it to generate all six.
Each asset is a separate API request. Use `--model MODEL_ID` to select another
available Gemini image model; the default requires an account with access to
`gemini-nano-banana-3`.
