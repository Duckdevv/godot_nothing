#include "nothing.h"
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/window.hpp>
#include <godot_cpp/core/object.hpp>
#include <godot_cpp/variant/callable_method_pointer.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void Nothing::_notification(int p_what) {
	if (p_what == NOTIFICATION_POSTINITIALIZE) {
		connect("script_changed", callable_mp(this, &Nothing::nope_scrpit));
		connect("renamed", callable_mp(this, &Nothing::nope_name));
		connect("child_entered_tree", callable_mp(this, &Nothing::nope_chlid));
		set_process_internal(true);
	} else if (p_what == NOTIFICATION_ENTER_TREE) {
		nope_name();
		nope_scrpit();
	} else if (p_what == NOTIFICATION_INTERNAL_PROCESS) {
		kick_stuf();
	} else if (p_what == NOTIFICATION_EXIT_TREE && !is_rooot()) {
		callable_mp(this, &Nothing::come_bak).call_deferred(get_parent()->get_instance_id(), get_index(), get_name());
	}
}

bool Nothing::is_rooot() const {
	SceneTree *tre = get_tree();
	if (Engine::get_singleton()->is_editor_hint()) {
		return tre->get_edited_scene_root() == this;
	}
	return tre->get_current_scene() == this || get_parent() == tre->get_root();
}

void Nothing::nope_scrpit() {
	callable_mp(this, &Nothing::kick_scrpit).call_deferred();
}

void Nothing::kick_scrpit() {
	if (get_script().get_type() != Variant::NIL) {
		set_script(Variant());
		UtilityFunctions::print("Nothing rejected your script.");
	}
}

void Nothing::nope_name() {
	callable_mp(this, &Nothing::kick_name).call_deferred();
}

void Nothing::kick_name() {
	String nmae = get_name();
	bool is_fine = nmae.begins_with("Nothing") && (nmae == "Nothing" || nmae.substr(7).is_valid_int());
	if (!is_fine) {
		set_name("Nothing");
		UtilityFunctions::print("Nothing does not need another name.");
	}
}

void Nothing::nope_chlid(Node *chlid) {
	callable_mp(this, &Nothing::kick_chlid).call_deferred(chlid->get_instance_id());
}

void Nothing::kick_chlid(uint64_t chlid_id) {
	Node *chlid = Object::cast_to<Node>(ObjectDB::get_instance(chlid_id));
	if (chlid && is_inside_tree() && chlid->get_parent() == this) {
		if (is_rooot()) {
			UtilityFunctions::print("Nothing is ignoring your child.");
		} else {
			chlid->reparent(get_parent());
			UtilityFunctions::print("Nothing rejected your child.");
		}
	}
}

void Nothing::kick_stuf() {
	TypedArray<StringName> gruops = get_groups();
	for (int i = 0; i < gruops.size(); i++) {
		StringName gruop = gruops[i];
		if (!String(gruop).begins_with("_")) {
			remove_from_group(gruop);
			UtilityFunctions::print("Nothing does not join groups.");
		}
	}

	TypedArray<Dictionary> signls = get_signal_list();
	for (int i = 0; i < signls.size(); i++) {
		StringName signl = Dictionary(signls[i])["name"];
		TypedArray<Dictionary> conections = get_signal_connection_list(signl);
		for (int j = 0; j < conections.size(); j++) {
			Dictionary conection = conections[j];
			if (int(conection["flags"]) & CONNECT_PERSIST) {
				disconnect(signl, conection["callable"]);
				UtilityFunctions::print("Nothing has nothing to tell you.");
			}
		}
	}
}

void Nothing::come_bak(uint64_t dad_id, int idx, StringName nmae) {
	Node *dad = Object::cast_to<Node>(ObjectDB::get_instance(dad_id));
	if (!get_parent() && dad && dad->is_inside_tree() && idx < dad->get_child_count()) {
		Node *othr = dad->get_child(idx);
		if (othr->get_name() == nmae && !Object::cast_to<Nothing>(othr)) {
			othr->replace_by(this, true);
			if (!Engine::get_singleton()->is_editor_hint()) {
				othr->queue_free();
			}
			UtilityFunctions::print("Nothing refuses to become something.");
		}
	}
}

void Nothing::_validate_property(PropertyInfo &prop) const {
	if (prop.name != StringName("there_is")) {
		prop.usage &= ~PROPERTY_USAGE_EDITOR;
	}
}

void Nothing::_get_property_list(List<PropertyInfo> *lsit) const {
	lsit->push_back(PropertyInfo(Variant::STRING, "there_is", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_EDITOR | PROPERTY_USAGE_READ_ONLY));
}

bool Nothing::_get(const StringName &nmae, Variant &valeu) const {
	if (nmae == StringName("there_is")) {
		valeu = "nothing here";
		return true;
	}
	return false;
}
