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

#include "main.h"

#include "zones.h"
#include "map.h"

int findZoneType(std::string_view key) {
	for (size_t i = 0; i < ZONE_TYPES.size(); ++i) {
		if (ZONE_TYPES[i].key == key) {
			return static_cast<int>(i);
		}
	}
	return -1;
}

Zones::~Zones() {
	zones.clear();
}

bool Zones::addZone(const std::string &name, unsigned int id) {
	if (hasZone(name)) {
		return false;
	}
	if (used_ids.find(id) != used_ids.end()) {
		return false;
	}
	zones.emplace(name, id);
	used_ids.insert(id);
	return true;
}

bool Zones::addZone(const std::string &name) {
	return addZone(name, generateID());
}

bool Zones::hasZone(const std::string &name) {
	return zones.find(name) != zones.end();
}

bool Zones::hasZone(unsigned int id) {
	return used_ids.find(id) != used_ids.end();
}

void Zones::removeZone(const std::string &name) {
	if (!hasZone(name)) {
		return;
	}
	types.erase(zones[name]);
	used_ids.erase(zones[name]);
	zones.erase(name);
}

bool Zones::renameZone(const std::string &oldName, const std::string &newName) {
	auto it = zones.find(oldName);
	if (it == zones.end() || hasZone(newName)) {
		return false;
	}
	const unsigned int id = it->second;
	zones.erase(it);
	zones.emplace(newName, id);
	return true;
}

int Zones::nameUnlistedZones() {
	int named = 0;
	for (const unsigned int id : painted_ids) {
		if (id == 0 || hasZone(id)) {
			continue;
		}
		std::string name = "Unnamed zone " + std::to_string(id);
		while (hasZone(name)) {
			name += "'";
		}
		addZone(name, id);
		++named;
	}
	painted_ids.clear();
	return named;
}

const std::string &Zones::getType(unsigned int id) const {
	static const std::string common;
	auto it = types.find(id);
	return it == types.end() ? common : it->second;
}

void Zones::setType(unsigned int id, const std::string &type) {
	if (type.empty() || !hasZone(id)) {
		types.erase(id);
	} else {
		types[id] = type;
	}
}

unsigned int Zones::generateID() {
	unsigned int id = 1;
	while (used_ids.find(id) != used_ids.end()) {
		id++;
	}
	return id;
}
