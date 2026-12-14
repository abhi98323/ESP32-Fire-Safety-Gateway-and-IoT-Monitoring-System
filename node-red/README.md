# Node-RED flow

Put your exported flow here as `flows.json`.

How to export:
1. Open Node-RED (`http://localhost:1880`).
2. Menu (three lines, top right) -> Export -> "all flows" -> JSON -> Download.
3. Save the file as `node-red/flows.json`.
4. Open it in a text editor and replace your real Telegram chat ID (the number in `CHAT_ID` / `chatId`) with `123456789`.
5. Search the file for your bot token and your InfluxDB token. Neither should appear (Node-RED stores credentials separately), but check before committing.
