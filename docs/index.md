# Sekrit

[Dev Chronicles](../log/chronicles.md)

[Future](Future.md)

[Parts](Parts.md)

[Campaign](Campaign.md)

[Status](Status.md)

## Musts

### SciNova and StripRGB brands

* Set up the StripRGB accounts: a Google account, a GitHub organization with its dev account, and an account on each social media platform.
* Move the repository to the StripRGB GitHub, with its past git history reconstructed: the first commit by SciNova, everything after it by the StripRGB dev account.
* Publish the site on GitHub Pages.

### WASM simulator

## Shoulds

### Product brand rename

## Alchemists

Two separate groups, differentiated by what they need from the project.

**Users** — people who want to try the product. The web simulator, built on the `wasm/` work, is their access point, and doubles as a development tool for the project itself.

**Developers** — people who want to build their own games or apps for the strip. This needs a real build-and-load pipeline — compiling untrusted code safely, then loading it onto the strip — which doesn't exist yet.
