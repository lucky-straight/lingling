# Changelog

Notable changes to lingling. Newest first.

## Unreleased

### Breaking changes

- **The project is now called lingling** (it was agamemnon). The repository
  moved to `lucky-straight/lingling` and the launcher script is now `./lingling`.
  If you ran `agamemnon install`, run `./lingling install` again and remove
  the old `agamemnon` symlink from your PATH. `GET /v1/models` now reports
  `owned_by: "lingling"`.
- **The `aga` prefix is now `ling`.** The binaries are `ling-run`,
  `ling-serve` and `ling-fse-pack`; environment variables are `LING_*`
  (`AGA_API_TOKEN` is now `LING_API_TOKEN`, `AGA_TOPK` is `LING_TOPK`, and so
  on); CMake options are `-DLING_*`; the autotune file is `.ling-tune`. The
  launcher and the binaries refuse to start while any `AGA_*` variable is set
  and name the variable to rename, so no setting (the API token above all) is
  dropped without notice. Run `lingling autotune` again to recreate the
  sizing file. Checkpoints on disk are unchanged.
- **The HTTP server listens on `127.0.0.1` by default** (it used to listen on
  `0.0.0.0`). To serve other machines, pass `--host 0.0.0.0` and set
  `LING_API_TOKEN`:

  ```bash
  LING_API_TOKEN=<token> lingling serve balanced --host 0.0.0.0 --port 8080
  ```

- CORS is off by default. Pass `--cors-origin <origin>` to allow browser pages
  from that origin.
- `POST` requests must use `Content-Type: application/json`.

### Security

- Optional bearer token (`LING_API_TOKEN`). The server warns at startup when it
  listens on a non-local address without one.
- Limits on request size, JSON nesting, request time, open connections, queued
  requests, `max_tokens` and prompt length. Invalid sampling options are
  rejected with a 400.
- When bound to loopback, requests must be addressed to a loopback host name.
- The server survives clients that disconnect while a reply is streaming.
- Chat message content is tokenized as plain text, so it cannot inject chat
  template markers. `/v1/completions` keeps the raw prompt, special tokens
  included.
- Error responses are valid, escaped JSON and do not echo internal exceptions.
- Model files are untrusted input. At load time the engine now checks:
  - every safetensors header: size, offsets, shapes, dtypes and byte counts;
  - `config.json` dimensions, against sane bounds;
  - every tensor the forward pass reads, including expert scales, zeros,
    codebooks and FSE offset tables, against the shapes the config implies.

  A corrupted or mismatched checkpoint now fails with a message naming the
  tensor, instead of crashing or reading outside the file.
- The tiktoken tokenizer runs in O(n log n) on long words (it was quadratic).
  Inputs with runs of more than 4096 bytes and no whitespace can now tokenize
  slightly differently at the 4096-byte cut. All other text is unchanged.
