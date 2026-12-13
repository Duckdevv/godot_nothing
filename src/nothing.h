#pragma once
#include <godot_cpp/classes/node.hpp>

namespace godot {

class Nothing : public Node {
	GDCLASS(Nothing, Node)

	void nope_scrpit();
	void kick_scrpit();
	void nope_name();
	void kick_name();
	void nope_chlid(Node *chlid);
	void kick_chlid(uint64_t chlid_id);
	void kick_stuf();
	void come_bak(uint64_t dad_id, int idx, StringName nmae);
	bool is_rooot() const;

protected:
	static void _bind_methods() {}
	void _notification(int p_what);
	void _validate_property(PropertyInfo &prop) const;
	void _get_property_list(List<PropertyInfo> *lsit) const;
	bool _get(const StringName &nmae, Variant &valeu) const;
};

}
