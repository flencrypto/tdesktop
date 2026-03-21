/*
This file is part of Telegram Desktop,
the official desktop application for the Telegram messaging service.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "data/data_msg_id.h"

namespace Main {
class Session;
} // namespace Main

namespace Data {

class Bookmarks final {
public:
	explicit Bookmarks(not_null<Main::Session*> session);
	~Bookmarks();

	void toggle(FullMsgId itemId);
	[[nodiscard]] bool has(FullMsgId itemId) const;
	[[nodiscard]] const std::vector<FullMsgId> &list() const;
	[[nodiscard]] rpl::producer<> updates() const;

	[[nodiscard]] QByteArray serialize() const;
	void applyLocal(QByteArray serialized);

private:
	const not_null<Main::Session*> _session;

	std::vector<FullMsgId> _list;
	rpl::event_stream<> _updates;

};

} // namespace Data
