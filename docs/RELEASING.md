# Releasing a Pebble face

The standard release steps for Sterling's Pebble faces, written from the Bar Graph 2 v2.0 release on 2027-01-01.
Sterling's words, the same day: "This is how I want to do all releases in the future."

Bar Graph 2 is the practice face ("a good test because it's low stakes"): the listing text and images keep getting
refined here, so the process is smooth when TallBoy and the Radium 2 update ship.

## 1. Settle the build

1. **Pick the store build.** The newest build is the store candidate. Store assets are made only from the final
   build; anything made earlier is a placeholder.
2. **Peer review first.** Sterling paused the v2.0 upload until the round 3 peer reviews came in and their fixes
   landed. Run the review, fold in the fixes, then make the final build.
3. **Versions.** The public version moves only on a store release (Bar Graph 2: 2.0); the internal version and
   build number move with every test build. Record the store build in the build table in `PROJECT_CONTEXT.md`.
4. **App UUID.** A new face, or a rebuild that replaces an older listing, needs its own UUID: the stores treat a
   matching UUID as an update of the existing app. Bar Graph 2 has its own UUID; the 2014 Bar Graph and its listing
   are untouched. For an update of an existing app, keep the UUID.
5. **Checks on the final build.** Install and run it on all seven watches in the emulator (end frames correct, no
   faults), check heap on Classic, and install the `.pbw` on a real watch from the phone.
6. **Preset contrast.** Every preset's digits should read clearly on their background; note any deliberate
   low-contrast pairs and near-duplicate presets.
7. **Public repo check.** The repos are public: before release, search the docs and code for references to private
   notes or files and reword them.

## 2. Make the store assets

All from the final build, with the tools in [`tools/store/`](../tools/store/README.md):

- **GIF per watch:** frame 1 is the finished face (a still render then shows the face), then the launch, then a hold
  before it repeats. See the GIF rule in the tools README.
- **Stills in other looks:** 4 per watch from the settings page's live preview (pixel-identical to the emulator).
  The Pebble store takes up to 8 per watch, so add 2-3 more there.
- **Banner per watch:** 720 x 320, from `banner.py`. Sterling looks at the set before it goes up.
- **On-watch shots:** real photos from Sterling (drawn mockups were tried for v2.0 and didn't look right).
- **All watches show 8:40 AM, Wed Sep 30.**

## 3. Write the listing

`STORE_LISTING.md` holds the copy. The first line says what the face is in plain words ("Read the time like a
chart"), then highlights, more features, permissions, platforms, and the story with credits and links to
predecessors. Sterling approves the wording. After release, the file is the live copy; later edits are drafts for
the next release.

## 4. Publish on Rebble, then import to the Pebble store

Both need Sterling's yes at the step that makes the listing public.

1. **Rebble** (dev-portal.rebble.io, signed in with Sterling's Google account): New App. The form has several
   steps (basic details, images, misc info, release) and saves nothing until the final submit, so have every
   asset ready and fill it in one sitting. Images: 5 per watch; banners: up to 3 per watch. Release: the `.pbw` and
   release notes. Press **Publish App to Store** once.
   - **If publishing shows an error, don't press it again.** Open the app list first: for v2.0 the first press
     showed a generic failure but had created the app, and the retry failed with "UUID already exists" (the app's
     own UUID).
2. **Pebble store** (developer.repebble.com/dashboard, Google sign-in): Import > Import by App IDs with the Rebble
   app ID copies the listing across (the import also archives the app publicly). Then, per watch tab: extra
   screenshots (up to 8) and the banner, with Save Changes on each tab.
3. **Check both public pages** show the description, screenshots and banner.

## 5. After release

- Put both store links at the top of `STORE_LISTING.md` and in `README.md` and `PROJECT_CONTEXT.md`.
- **Both stores are updated separately:** each new release (`.pbw` and notes) and each listing change (copy,
  screenshots, banners) goes to Rebble and to the Pebble store, one after the other. Whether the Pebble store picks
  up later Rebble changes by itself is not known, so assume it doesn't.
- On Rebble a banner swap is: Add the new one to an empty slot, then Delete the old one. Changes show at once; no
  re-publish needed.
- Description changes: Rebble's Edit Store Listing then Update & Publish (it may report "Failed to update app" even
  when the change went through: check the public page before retrying); Pebble store's Edit Listing then Save Changes.
  The Pebble dashboard's "Sync from Rebble" button is untried.

## After Bar Graph 2 v2.0 (Sterling, 2027-01-01)

- v2.0 holds unless a major bug turns up. As one of a family, Bar Graph 2 picks up relevant learnings and small
  updates from the other faces over time, without frequent releases.
- The store listing text and images will keep being refined.
- The main store GIF will be refined later: perhaps simpler, without the Quick View, with a longer hold at the end.
- A store listing feedback round with the peer reviewers is a later idea ("No rush though").
