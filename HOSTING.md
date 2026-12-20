# Free 24/7 hosting on GitHub Pages

The workflow in `.github/workflows/deploy.yml` compiles the C code to WebAssembly with Emscripten on GitHub's servers and publishes the result on GitHub Pages. It is free and stays online 24/7 (no sleeping server).

## Steps

1. Create a new **public** repository on GitHub, for example `restaurant-management-system`.
2. Upload all files from this folder to the repository (keep the folder structure, including the hidden `.github` folder), on the `main` branch.
3. Open the repository **Settings -> Pages**. Under **Build and deployment -> Source** choose **GitHub Actions**.
4. Open the **Actions** tab. Wait for the workflow "Build and deploy to GitHub Pages" to finish (about 2 minutes). If it did not start, open it and press **Run workflow**.
5. Your live link will be `https://<your-username>.github.io/<repository-name>/`.

## Notes

- Data (menu, sales, tables) is saved in the visitor's own browser storage, so every visitor has a separate copy. The "Reset saved data" button clears it.
- The browser version uses the same `src/` files. The only web-specific code is inside `#ifdef __EMSCRIPTEN__` in `src/utils.c`.
- Submit the normal project ZIP (with `README.txt`, `src/` and `data/`) to the university. The web version is only for showing the project online.
