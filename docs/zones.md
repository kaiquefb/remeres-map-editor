# Zones

A zone is a named set of tiles. Paint it in the Zone Palette: add a zone, name it, click it in the list and draw on the map. **Paint selected zone** brings the brush back after another tool was used. Hold Shift and drag to fill a rectangle, and hold Ctrl to erase. A zone can cover several floors; change the floor and keep painting with the same zone selected.

Only tiles with a ground can be painted.

## Types

Each zone has a type, which says what the area is for. Choose it below the list.

| Type | Stored as | Outline | Use |
| --- | --- | --- | --- |
| Common | nothing | blue | Areas used by scripts |
| Hunt instance | `hunt` | red | A hunt that players can enter in a private copy |
| Boss instance | `boss` | purple | A boss room that groups can enter in a private copy |

The type only labels the area. The rules of each instance belong to the server.

The field above the list shows one type at a time. A new zone gets the type shown there.

The outline follows the edge of the painted tiles on the current floor. It appears with View > Show special, and hides when the map is zoomed out more than 10 times.

## Files

The map stores the zone ids of each tile. The zone file next to it, `<map>-zones.xml`, stores the names and types:

```xml
<zones>
	<zone name="Haunted Tomb" zoneid="1" type="hunt" />
	<zone name="Arena" zoneid="2" />
</zones>
```

A common zone has no `type`, so files written before types existed load without changes. A type this editor does not know is kept when the map is saved.

An editor without zone types drops them when it saves the map. Export writes the names, types and positions of every zone to one file, which can be imported into another version of the same map.

When a map has painted zones that the zone file does not list, for example because the file was not copied with the map, the editor lists them as `Unnamed zone <id>`. Rename them to keep them or remove them to clear their tiles.
