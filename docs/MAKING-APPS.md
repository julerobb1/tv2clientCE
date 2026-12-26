# Making apps for Mediaroom Desktop (TV2ClientCE 2.6.31312.0)

Read-only research, Dec 22, 2026. Sources: decompiled client in `/workspace/uverse-decomp/src/`, the unpacked UI content in `/workspace/uverse-ui-assets/Uverse-UI-Assets/content/` (from `content.dat`/`content.dir`), the saved AT&T Help app page `/workspace/uverse-docs/MPFTemplateBuilder.aspx`, and `/workspace/tv2clientCE-dev/`. Nothing was run or changed on G15/PGN.

## 1. What kind of apps this client runs

**It runs MPF apps (Mediaroom Presentation Framework).** An app is a set of XML pages written in MRML (Mediaroom Markup Language), with optional JScript.
- Every page starts with the root element `<uidescription>` (AT&T's Help app uses `<uidescription version="3.0">`). App pages use `<MrmlPage>`, which is `MrmlPage : ApplicationPage` in the code. Its log name is `"MPF: " + BaseUri`.
- Pages are loaded by URL. The client asks for `application/vnd.microsoft-tvui+xml` (`Gadget.s_TVGadgetContentType`) and accepts `application/vnd.microsoft-tvui+xml`, `application/xml` or `text/xml`. Any other Content-Type fails with "Unsupported Content-Type".
- Tags the page loader knows (`Gadget._gadgetMap`): Button, Text, TextBox, EditText, Image, Panel, VerticalFlowPanel, HorizontalFlowPanel, Menu, MenuItem, BoundList, BoundMenu, ListItem, Subpage, Video, ProgressBar, BusyIndicator, Scripts, DataSource, Definitions, Animations, Header, Page, MrmlPage, MainMenu, ConfigurableMenu, and the Physics* templates.
- Logic goes in `<Actions>`, which hold `<Action>` and `<Event>` elements. Action types used in the built-in pages and the AT&T Help app: navigate, set, show, hide, focus, invoke, timeout, conditional, event, tune, submit, dialog, ping, animation, and script.
- Scripting is JScript inside `<Scripts><Script>`. External scripts must end in `.js` and use a JavaScript content type (`Scripts.SupportedScriptContentTypes`). The script engine itself is native, in `TV2Engine.dll` (`TV2Engine_Script_*`).
- An app can carry a manifest: `<Header><AppManifest ...>`. It can set `mainlayer`, `autodisposelayers`, `requirecloudtoken` and `maxcachetime`, and list `<AppUrls><Url>` entries. Those URLs limit which addresses the app may load (`avp.c(Uri)` checks `IsBaseOf`). **No signature or certificate check on app pages was found in the decompiled code.**

**What it does not use for apps:**
- No XAML/BAML/PresentationHost/Silverlight code was found.
- No managed plugin model (`AppBase` / `IApplication`) was found. `ApplicationManager` is the internal class `fw`, which starts startup apps and handles the app keys.
- There is a leftover managed-assembly loader: `DemoPage.OnClick_LaunchApp` runs `DemoPage.AppName` (default `"app.exe"`) with `AppDomain.ExecuteAssembly` in "TV2 Managed App Domain". But `Demo.xml` is not reachable from any navigation target, so this is not a practical app path.
- "XHTML" only shows up as a URL-channel media type (`bcd.UrlMediaType.XHTML`). No HTML browser was found.

## 2. How an app gets launched

**Main Menu entries** come from `ConfigurableMenus.xml` in the content archive. The current Main Menu has Guide, Favorites, Recordings, On Demand, Search, Help and Settings. The client first checks the server/device value `ConfigurableMenus`. If that value holds menu XML, it is used instead of the file (`aas.g()`, `t5.ho()`).

**Menu targets** are names that `NavigationTargets.xml` maps to locations:
- `search` goes to `page:http://uverse-sas2.att.com/Search/?__MPF=t_300000`
- `vodhelp` (Help) goes to `page:https://wams.iac.asp.att.net/WAMSPresentation/Launch.aspx?providerid=745`
- On Demand goes to `VodStorefront`

So AT&T's Search, On Demand and Help were MPF apps hosted on AT&T servers. Those servers are gone, which is why Search does nothing in our setup.

The device value `NavigationTargetMappingFile` can add or replace these mappings. Its value can be a file or the XML itself: `anz` treats a value that starts with `<` as inline XML. Remote mapping files are refused ("allowRemoteTargets can only be true in TV2INTERNAL builds").

**Other launch paths:**
- **Startup apps:** `StartupApplicationConfig.xml` lists `<App url="page:..."/>` entries that load at startup. It is in the content archive, and the comment-only copy we have starts nothing.
- **Remote color/app keys:** the `app1`–`app6` and `help` keys map to the device values `AppKeyURL1`–`AppKeyURL6` and `AppHelpURL`. The code only acts on them when the URL starts with `TEST:` (`fw.q`), so they are not a general app launcher.
- **URL channels:** a channel described as a URL channel can navigate to its URL (`bcd.rm()`).
- **Companion HTTP API:** the client has a built-in companion server (default port 53208). `open?url=...` navigates to a URL or to `target:<name>`, and `apps` lists running apps. Whether this server starts in our desktop setup has not been tested.

**`Header.xml`** (from `GetHeaderXML`, saved as `feeds/Header.xml`) holds ratings, roles, categories and program values only. It does not define menu entries.

## 3. Limits in our desktop setup

1. **Secure PF (HTTPS requirement).** `tv2config.xml` (a loose file in `drive/Hard Disk/TV2ClientCE/Content/`) has `-requiresecurepf true`. With that set, app pages and data sources must come over `https:`, `file:`, `storage:`, or the content folder. Plain `http:` fails with **"Executable data requires SSL"** (`uv.d`). It also rewrites `http:` to `https:` (`uv.c`). Our mock server is plain HTTP on 127.0.0.1:18080, and the engine stub has no TLS support.
2. **Content overrides are off.** Loose override files under `storage://device/store/mpf/_contentOverride/Content` are only used when `TV2SecureCore_IsDevelopmentPlatform()` is true. Our stub returns 0, so changing `ConfigurableMenus.xml` or `NavigationTargets.xml` means repacking `content.dat`/`content.dir`. Using the device values avoids repacking.
3. **Scripts probably don't run yet.** The stub's `TV2Engine_Script_Execute` only hands back a fake host and runs nothing, and `Script_GetRequest`/`WaitForRequest` return 0. Pages that only use declarative actions should still work. Pages that rely on JScript, like AT&T's Help app, probably won't until the stub gets a real script engine. This is based on reading the code; it has not been tested live.
4. **Mock server responses.** `MrMockServer.cs` returns `text/plain` for anything that isn't SOAP/`.asmx`, and it returns empty results for `GetAllDeviceValues`/`GetDeviceValues`. Both need to change before it can host apps or send menu/target settings.

## 4. Easiest practical route (proposed, not yet tested)

1. **Allow local HTTP app pages.** Either change `-requiresecurepf true` to `false` in the loose `tv2config.xml`, or serve apps as `file:` URLs from the drive folder.
2. **Serve the app from the mock server** under something like `/apps/hello.xml`, with `Content-Type: application/vnd.microsoft-tvui+xml`.
3. **Add a menu entry without repacking content.** Return device values from `GetAllDeviceValues`, for example:
   `<GetAllDeviceValuesResult><DeviceValue Key="ConfigurableMenus" Value="...escaped ConfigurableMenus.xml with an extra LinkMenuItem..." /></GetAllDeviceValuesResult>`
   The `DeviceValue` format (`Key`/`Value` attributes) comes from `u5.bb`. A lighter first test: keep the existing menu and set `NavigationTargetMappingFile` to inline XML that points `search` at the new app, e.g. `<mappings><target name="search" location="page:http://127.0.0.1:18080/apps/hello.xml"/></mappings>`. Then Main Menu > Search opens the app.

### Starter page (declarative, no JScript)

```xml
<?xml version="1.0" encoding="utf-8"?>
<uidescription version="3.0">
  <MrmlPage id="HelloPage" appid="HelloApp" background="argb(255,0,25,40)" pagelayout="widescreen">
    <Text id="Title" left="80" top="50" width="900" height="60" fontstyle="Bold24">Hello from my Mediaroom app</Text>
    <Text id="Msg" left="80" top="140" width="900" height="50">Press OK on a button.</Text>
    <Button id="BtnHello" left="80" top="230" width="300" height="60" focustarget="true">Say hello
      <Actions>
        <Event type="onclick" action="ShowHello"/>
      </Actions>
    </Button>
    <Button id="BtnExit" left="80" top="310" width="300" height="60">Back to TV
      <Actions>
        <Event type="onclick" action="GoTV"/>
      </Actions>
    </Button>
    <Actions>
      <Action name="ShowHello" type="set" target="Msg" property="text" data="Hello, Julian!"/>
      <Action name="GoTV" type="navigate" data="back"/>
    </Actions>
  </MrmlPage>
</uidescription>
```

The structure follows the real pages (`<uidescription>` + `<MrmlPage>` + `<Actions>`). The exact attribute names for `set` (`property`/`data`) and the `back` target are the usual MRML forms, but I did not check them against the action parser. Treat them as the first things to test.

## Not verified
- Nothing here was run on G15 or PGN.
- Whether the companion server (port 53208) starts in the desktop setup.
- Whether `file:` pages load correctly from the mapped drive.
- The exact `set`/`back` syntax in the starter page.
