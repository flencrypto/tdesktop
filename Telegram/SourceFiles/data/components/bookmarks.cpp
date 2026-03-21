/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "data/components/bookmarks.h"

#include "main/main_session.h"
#include "storage/serialize_common.h"
#include "storage/storage_account.h"

namespace Data {
namespace {

constexpr auto kMaxBookmarks = 100;

} // namespace

Bookmarks::Bookmarks(not_null<Main::Session*> session)
: _session(session) {
}

Bookmarks::~Bookmarks() = default;

void Bookmarks::toggle(FullMsgId itemId) {
	const auto it = ranges::find(_list, itemId);
	if (it != end(_list)) {
		_list.erase(it);
	} else {
		_list.insert(begin(_list), itemId);
		if (int(_list.size()) > kMaxBookmarks) {
			_list.resize(kMaxBookmarks);
		}
	}
	_updates.fire({});
	_session->local().writeSearchSuggestionsDelayed();
}

bool Bookmarks::has(FullMsgId itemId) const {
	return ranges::contains(_list, itemId);
}

const std::vector<FullMsgId> &Bookmarks::list() const {
	return _list;
}

rpl::producer<> Bookmarks::updates() const {
	return _updates.events();
}

QByteArray Bookmarks::serialize() const {
	if (_list.empty()) {
		return {};
	}
	const auto count = int(_list.size());
	const auto size = 2 * sizeof(quint32)
		+ count * (sizeof(quint64) + sizeof(qint64));
	auto stream = Serialize::ByteArrayWriter(size);
	stream
		<< quint32(AppVersion)
		<< quint32(count);
	for (const auto &id : _list) {
		stream << quint64(id.peer.value) << qint64(id.msg.bare);
	}
	return std::move(stream).result();
}

void Bookmarks::applyLocal(QByteArray serialized) {
	_list.clear();
	if (serialized.isEmpty()) {
		return;
	}
	auto stream = Serialize::ByteArrayReader(std::move(serialized));
	auto version = quint32(0);
	stream >> version;
	if (!stream.ok()) {
		return;
	}
	auto count = quint32(0);
	stream >> count;
	if (!stream.ok() || count > quint32(kMaxBookmarks)) {
		return;
	}
	_list.reserve(count);
	for (auto i = quint32(0); i < count; ++i) {
		auto peer = quint64(0);
		auto msg = qint64(0);
		stream >> peer >> msg;
		if (!stream.ok()) {
			break;
		}
		_list.push_back({ PeerId(peer), MsgId(msg) });
	}
}

} // namespace Data
