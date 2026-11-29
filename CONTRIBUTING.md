# Contributing

Thanks for helping make this project useful and safe for DIY builders.

## Before contributing

- Open an issue for significant design changes, hardware decisions, or new dependencies.
- Keep the initial scope focused on louvre adjustment; do not assume window-covering
  opening/closing is required.
- Clearly mark proposed or unverified hardware assumptions.
- Never include secrets, personal data, or credentials in code, logs, or examples.

## Development

1. Install PlatformIO Core 6.x or newer.
2. Run `pio run` before submitting firmware changes.
3. Add focused tests for new behavior where practical and describe any manual hardware
   checks. Do not test a motorized mechanism without an appropriate safe setup.
4. Update relevant documentation and roadmap status when behavior or architecture changes.
5. Use the pull request template and explain safety/compatibility impacts.

Keep firmware modular, prefer non-blocking state machines, validate external input, and
surface failures explicitly. Never claim position feedback or safety behavior that the
selected hardware does not provide.

## Commit identity

After initializing this folder as a Git repository, set the repository-local author
identity before committing:

```sh
git config user.name "Colin Brown"
git config user.email "colinmakerofthings@gmail.com"
```

These settings are intentionally local to this repository; do not use a different
account identity for project commits.
