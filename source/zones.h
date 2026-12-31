//////////////////////////////////////////////////////////////////////
// This file is part of Remere's Map Editor
//////////////////////////////////////////////////////////////////////
// Remere's Map Editor is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// Remere's Map Editor is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program. If not, see <http://www.gnu.org/licenses/>.
//////////////////////////////////////////////////////////////////////

#ifndef RME_ZONES_H_
#define RME_ZONES_H_

typedef std::map<std::string, unsigned int> ZoneMap;

// What a zone is for. The key is what the zone file stores; a common zone stores none.
struct ZoneType {
	std::string_view key;
	const char* label;
	// Color of the outline on the map
	uint8_t red;
	uint8_t green;
	uint8_t blue;
};

inline constexpr std::array<ZoneType, 3> ZONE_TYPES = { {
	{ "", "Common", 64, 200, 255 },
	{ "hunt", "Hunt instance", 255, 64, 64 },
	{ "boss", "Boss instance", 210, 90, 255 },
} };

// Index in ZONE_TYPES, or -1 for a type this editor does not know
int findZoneType(std::string_view key);

class Zones {
public:
	Zones(Map &map) :
		map(map) { }
	virtual ~Zones();

	unsigned int getZoneID(std::string name) const {
		auto it = zones.find(name);
		if (it == zones.end()) {
			return 0;
		}
		return it->second;
	}
	bool addZone(const std::string &name);
	bool addZone(const std::string &name, unsigned int id);
	bool hasZone(const std::string &name);
	bool hasZone(unsigned int id);
	void removeZone(const std::string &name);
	// Keeps the id, so the painted tiles stay in the zone
	bool renameZone(const std::string &oldName, const std::string &newName);

	// Ids found on tiles while a map loads
	void addPaintedId(unsigned int id) {
		painted_ids.insert(id);
	}
	// Names the painted zones that the zone file does not list, so that a new zone
	// cannot take their id and inherit their tiles. Returns how many it named.
	int nameUnlistedZones();

	// Empty for a common zone. A type this editor does not know is kept as it was loaded.
	const std::string &getType(unsigned int id) const;
	void setType(unsigned int id, const std::string &type);

	ZoneMap zones;

	ZoneMap::iterator begin() {
		return zones.begin();
	}
	ZoneMap::const_iterator begin() const {
		return zones.begin();
	}
	ZoneMap::iterator end() {
		return zones.end();
	}
	ZoneMap::const_iterator end() const {
		return zones.end();
	}

private:
	Map &map;
	std::unordered_set<unsigned int> used_ids;
	std::unordered_map<unsigned int, std::string> types;
	std::set<unsigned int> painted_ids;

	unsigned int generateID();
};

#endif
