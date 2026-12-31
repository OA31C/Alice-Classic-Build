#pragma once

#include "gui_element_types.hpp"
#include "gui_listbox_templates.hpp"
#include "gui_piechart_templates.hpp"
#include "gui_graphics.hpp"
#include "gui_common_elements.hpp"
#include "province_templates.hpp"
#include "color.hpp"
#include "triggers.hpp"
#include "gui_province_window.hpp"
#include "demographics.hpp"
#include "economy_stats.hpp"
#include "politics.hpp"

// These live in alice_ui.cpp. alice_ui.hpp includes this file, so they are only declared here.
namespace alice_ui {
std::unique_ptr<ui::element_base> make_pop_details_main(sys::state& state);
void describe_conversion(sys::state& state, text::columnar_layout& contents, dcon::pop_id ids);
void describe_migration(sys::state& state, text::columnar_layout& contents, dcon::pop_id ids);
void describe_colonial_migration(sys::state& state, text::columnar_layout& contents, dcon::pop_id ids);
void describe_emigration(sys::state& state, text::columnar_layout& contents, dcon::pop_id ids);
void describe_promotion(sys::state& state, text::columnar_layout& contents, dcon::pop_id ids);
void describe_demotion(sys::state& state, text::columnar_layout& contents, dcon::pop_id ids);
void describe_con(sys::state& state, text::columnar_layout& contents, dcon::pop_id ids);
void describe_mil(sys::state& state, text::columnar_layout& contents, dcon::pop_id ids);
void describe_lit(sys::state& state, text::columnar_layout& contents, dcon::pop_id ids);
void describe_growth(sys::state& state, text::columnar_layout& contents, dcon::pop_id ids);
void describe_assimilation(sys::state& state, text::columnar_layout& contents, dcon::pop_id ids);
} // namespace alice_ui

namespace ui {

std::vector<dcon::pop_id> const& get_pop_window_list(sys::state& state);
dcon::pop_id get_pop_details_pop(sys::state& state);

using alice_ui::describe_conversion;
using alice_ui::describe_migration;
using alice_ui::describe_colonial_migration;
using alice_ui::describe_emigration;
using alice_ui::describe_con;
using alice_ui::describe_mil;
using alice_ui::describe_lit;
using alice_ui::describe_growth;
using alice_ui::describe_assimilation;

inline void describe_promotion_demotion(sys::state& state, text::columnar_layout& contents, dcon::pop_id ids) {
	alice_ui::describe_promotion(state, contents, ids);
	text::add_line_break_to_layout(state, contents);
	alice_ui::describe_demotion(state, contents, ids);
}

class popwin_state_population : public simple_text_element_base {
public:
	void on_update(sys::state& state) noexcept override {
		auto content = retrieve<dcon::state_instance_id>(state, parent);
		auto total_pop = state.world.state_instance_get_demographics(content, demographics::total);
		set_text(state, text::prettify(int32_t(total_pop)));
	}
	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		auto box = text::open_layout_box(contents, 0);
		text::localised_format_box(state, contents, box, std::string_view("provinceview_totalpop"), text::substitution_map{});
		text::close_layout_box(contents, box);
	}
};

class popwin_religion_type : public religion_type_icon {
public:
	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		if(parent) {
			describe_conversion(state, contents, retrieve<dcon::pop_id>(state, parent));
		}
	}
};

class province_growth_indicator : public opaque_element_base {
public:
	void on_update(sys::state& state) noexcept override {
		auto content = retrieve<dcon::province_id>(state, parent);
		auto result = demographics::get_monthly_pop_increase(state, content);
		if(result > 0) {
			frame = 0;
		} else if(result < 0) {
			frame = 2;
		} else {
			frame = 1;
		}
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {

			auto box = text::open_layout_box(contents);
			text::localised_format_box(state, contents, box, "pop_growth_1");
			auto content = retrieve<dcon::province_id>(state, parent);
			auto result = demographics::get_monthly_pop_increase(state, content);

			if(result >= 0) {
				text::add_to_layout_box(state, contents, box, std::string_view{"+"}, text::text_color::green);
				text::add_to_layout_box(state, contents, box, int64_t(result), text::text_color::green);
			} else {
				text::add_to_layout_box(state, contents, box, int64_t(result), text::text_color::red);
			}
			text::close_layout_box(contents, box);

	}
};

class state_growth_indicator : public opaque_element_base {
public:
	void on_update(sys::state& state) noexcept override {
		auto content = retrieve<dcon::state_instance_id>(state, parent);
		auto result = demographics::get_monthly_pop_increase(state, content);
		if(result > 0) {
			frame = 0;
		} else if(result < 0) {
			frame = 2;
		} else {
			frame = 1;
		}
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {

			auto box = text::open_layout_box(contents);
			text::localised_format_box(state, contents, box, "pop_growth_1");
			auto content = retrieve<dcon::state_instance_id>(state, parent);
			auto result = demographics::get_monthly_pop_increase(state, content);

			if(result >= 0) {
				text::add_to_layout_box(state, contents, box, std::string_view{"+"}, text::text_color::green);
				text::add_to_layout_box(state, contents, box, int64_t(result), text::text_color::green);
			} else {
				text::add_to_layout_box(state, contents, box, int64_t(result), text::text_color::red);
			}
			text::close_layout_box(contents, box);

	}
};

class nation_growth_indicator : public opaque_element_base {
public:
	void on_update(sys::state& state) noexcept override {
		auto content = retrieve<dcon::nation_id>(state, parent);
		auto result = demographics::get_monthly_pop_increase(state, content);
		if(result > 0) {
			frame = 0;
		} else if(result < 0) {
			frame = 2;
		} else {
			frame = 1;
		}
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {

			auto box = text::open_layout_box(contents);
			text::localised_format_box(state, contents, box, "pop_growth_1");
			auto content = retrieve<dcon::nation_id>(state, parent);
			auto result = demographics::get_monthly_pop_increase(state, content);

			if(result >= 0) {
				text::add_to_layout_box(state, contents, box, std::string_view{"+"}, text::text_color::green);
				text::add_to_layout_box(state, contents, box, int64_t(result), text::text_color::green);
			} else {
				text::add_to_layout_box(state, contents, box, int64_t(result), text::text_color::red);
			}
			text::close_layout_box(contents, box);

	}
};

class pop_revolt_faction : public opaque_element_base {
public:
	bool show = false;

	int32_t get_icon_frame(sys::state& state) noexcept {
		auto content = retrieve<dcon::pop_id>(state, parent);

		auto fat_id = dcon::fatten(state.world, content);
		auto rebel_fact = fat_id.get_pop_rebellion_membership().get_rebel_faction().get_type();
		if(rebel_fact) {
			show = true;
			auto icon = rebel_fact.get_icon();
			return int32_t(icon - 1);
		} else {
			show = false;
			return int32_t(0);
		}
	}

	void on_update(sys::state& state) noexcept override {
		frame = get_icon_frame(state);
	}

	void render(sys::state& state, int32_t x, int32_t y) noexcept override {
		if(show)
			opaque_element_base::render(state, x, y);
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return show ? tooltip_behavior::variable_tooltip : tooltip_behavior::no_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		if(show) {
			auto content = retrieve<dcon::pop_id>(state, parent);
			auto fat_id = dcon::fatten(state.world, content);
			auto rebel_fact = fat_id.get_pop_rebellion_membership().get_rebel_faction().get_type();
			auto box = text::open_layout_box(contents, 0);
			if(rebel_fact) {
				text::add_to_layout_box(state, contents, box, rebel_fact.get_name());
				if(auto desc = rebel_fact.get_description(); state.key_is_localized(desc)) {
					text::add_divider_to_layout_box(state, contents, box);
					text::add_to_layout_box(state, contents, box, desc);
				}
			}
			text::close_layout_box(contents, box);
		}
	}
};

class pop_movement_social : public opaque_element_base {
public:

	bool show = false;
	int32_t get_icon_frame(sys::state& state) noexcept {
		Cyto::Any payload = dcon::pop_id{};
		parent->impl_get(state, payload);
		auto content = retrieve<dcon::pop_id>(state, parent);

		auto fat_id = dcon::fatten(state.world, content);
		auto movement_fact = fat_id.get_pop_movement_membership().get_movement().get_associated_issue_option();
		if(movement_fact) {
			auto parent_issue = movement_fact.get_parent_issue();
			if(parent_issue.get_issue_type() != uint8_t(culture::issue_category::social)) {
				show = false;
			} else {
				int32_t count = 0;
				for(; count < int32_t(state.culture_definitions.social_issues.size()); ++count) {
					if(state.culture_definitions.social_issues[count] == parent_issue)
						break;
				}
				show = true;
				return count;
			}
		}
		show = false;
		return int32_t(0);
	}

	void on_update(sys::state& state) noexcept override {
		frame = get_icon_frame(state);
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return show ? tooltip_behavior::variable_tooltip : tooltip_behavior::no_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		if(show) {
			auto content = retrieve<dcon::pop_id>(state, parent);
			auto fat_id = dcon::fatten(state.world, content);
			auto movement_fact = fat_id.get_pop_movement_membership();
			auto box = text::open_layout_box(contents, 0);
			if(movement_fact) {
				auto movement_issue = movement_fact.get_movement().get_associated_issue_option();
				text::add_to_layout_box(state, contents, box, movement_issue.get_movement_name());
			}
			text::close_layout_box(contents, box);
		}
	}

	void render(sys::state& state, int32_t x, int32_t y) noexcept override {
		if(show)
			opaque_element_base::render(state, x, y);
	}
};

class pop_movement_political : public opaque_element_base {
public:
	bool show = false;

	int32_t get_icon_frame(sys::state& state) noexcept {
		auto content = retrieve<dcon::pop_id>(state, parent);
		auto fat_id = dcon::fatten(state.world, content);
		auto movement_fact = fat_id.get_pop_movement_membership().get_movement().get_associated_issue_option();
		if(movement_fact) {
			auto parent_issue = movement_fact.get_parent_issue();
			if(parent_issue.get_issue_type() != uint8_t(culture::issue_category::political)) {
				show = false;
			} else {
				int32_t count = 0;
				for(; count < int32_t(state.culture_definitions.political_issues.size()); ++count) {
					if(state.culture_definitions.political_issues[count] == parent_issue)
						break;
				}
				show = true;
				return count;
			}
		}
		show = false;
		return int32_t(0);
	}

	void on_update(sys::state& state) noexcept override {
		frame = get_icon_frame(state);
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return show ? tooltip_behavior::variable_tooltip : tooltip_behavior::no_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		if(show) {
			auto content = retrieve<dcon::pop_id>(state, parent);
			auto fat_id = dcon::fatten(state.world, content);
			auto movement_fact = fat_id.get_pop_movement_membership();
			auto box = text::open_layout_box(contents, 0);
			if(movement_fact) {
				auto movement_issue = movement_fact.get_movement().get_associated_issue_option();
				text::add_to_layout_box(state, contents, box, movement_issue.get_movement_name());
			}
			text::close_layout_box(contents, box);
		}
	}

	void render(sys::state& state, int32_t x, int32_t y) noexcept override {
		if(show)
			opaque_element_base::render(state, x, y);
	}
};

class pop_movement_flag : public flag_button {
public:
	bool show = false;

	dcon::national_identity_id get_current_nation(sys::state& state) noexcept override {
		auto pop = retrieve<dcon::pop_id>(state, parent);
		auto movement = state.world.pop_get_movement_from_pop_movement_membership(pop);
		if(movement) {
			if(auto id = state.world.movement_get_associated_independence(movement); id) {
				show = true;
				return id;
			}
		}
		show = false;
		// TODO: check if independence factions need the flag instead

		return dcon::national_identity_id{};
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return show ? flag_button::has_tooltip(state) : tooltip_behavior::no_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		if(show)
			flag_button::update_tooltip(state, x, y, contents);
	}

	void render(sys::state& state, int32_t x, int32_t y) noexcept override {
		if(show)
			flag_button::render(state, x, y);
	}

	void button_action(sys::state&) noexcept override { }
};

class pop_cash_reserve_text : public simple_text_element_base {
public:
	void on_update(sys::state& state) noexcept override {
		auto content = retrieve<dcon::pop_id>(state, parent);
		set_text(state, text::format_money(state.world.pop_get_savings(content)));
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		auto content = retrieve<dcon::pop_id>(state, parent);

		auto fat_id = dcon::fatten(state.world, content);
		auto box = text::open_layout_box(contents, 0);
		text::localised_single_sub_box(state, contents, box, std::string_view("pop_daily_money"), text::variable_type::val, text::fp_currency{state.world.pop_get_savings(fat_id.id)});
		text::close_layout_box(contents, box);
	}
};
class pop_size_text : public simple_text_element_base {
public:
	void on_update(sys::state& state) noexcept override {
		auto content = retrieve<dcon::pop_id>(state, parent);

		auto const fat_id = dcon::fatten(state.world, content);
		set_text(state, std::to_string(int32_t(fat_id.get_size())));
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		auto pop = retrieve<dcon::pop_id>(state, parent);
		auto growth = int64_t(demographics::get_monthly_pop_increase(state, pop));
		auto promote = -int64_t(demographics::get_estimated_type_change(state, pop));
		auto assimilation = -int64_t(demographics::get_estimated_assimilation(state, pop));
		auto internal_migration = -int64_t(demographics::get_estimated_internal_migration(state, pop));
		auto colonial_migration = -int64_t(demographics::get_estimated_colonial_migration(state, pop));
		auto emigration = -int64_t(demographics::get_estimated_emigration(state, pop));
		auto total = int64_t(growth) + promote + assimilation  + internal_migration + colonial_migration + emigration;

		{
			auto box = text::open_layout_box(contents);
			text::localised_format_box(state, contents, box, "pop_size_1");
			if(total >= 0) {
				text::add_to_layout_box(state, contents, box, std::string_view{"+"}, text::text_color::green);
				text::add_to_layout_box(state, contents, box, total, text::text_color::green);
			} else {
				text::add_to_layout_box(state, contents, box, total, text::text_color::red);
			}
			text::close_layout_box(contents, box);
		}
		text::add_line_break_to_layout(state, contents);
		{
			auto box = text::open_layout_box(contents);
			text::localised_format_box(state, contents, box, "pop_size_2");
			if(growth >= 0) {
				text::add_to_layout_box(state, contents, box, std::string_view{"+"}, text::text_color::green);
				text::add_to_layout_box(state, contents, box, growth, text::text_color::green);
			} else {
				text::add_to_layout_box(state, contents, box, growth, text::text_color::red);
			}
			text::close_layout_box(contents, box);
		}
		{
			auto box = text::open_layout_box(contents);
			text::localised_format_box(state, contents, box, "pop_size_3");
			if(promote >= 0) {
				text::add_to_layout_box(state, contents, box, std::string_view{"+"}, text::text_color::green);
				text::add_to_layout_box(state, contents, box, promote, text::text_color::green);
			} else {
				text::add_to_layout_box(state, contents, box, promote, text::text_color::red);
			}
			text::close_layout_box(contents, box);
		}
		{
			auto box = text::open_layout_box(contents);
			text::localised_format_box(state, contents, box, "pop_size_4");
			if(assimilation >= 0) {
				text::add_to_layout_box(state, contents, box, std::string_view{"+"}, text::text_color::green);
				text::add_to_layout_box(state, contents, box, assimilation, text::text_color::green);
			} else {
				text::add_to_layout_box(state, contents, box, assimilation, text::text_color::red);
			}
			text::close_layout_box(contents, box);
		}
		{
			auto box = text::open_layout_box(contents);
			text::localised_format_box(state, contents, box, "pop_size_5");
			if(internal_migration >= 0) {
				text::add_to_layout_box(state, contents, box, std::string_view{"+"}, text::text_color::green);
				text::add_to_layout_box(state, contents, box, internal_migration, text::text_color::green);
			} else {
				text::add_to_layout_box(state, contents, box, internal_migration, text::text_color::red);
			}
			text::close_layout_box(contents, box);
		}
		{
			auto box = text::open_layout_box(contents);
			text::localised_format_box(state, contents, box, "pop_size_6");
			if(colonial_migration >= 0) {
				text::add_to_layout_box(state, contents, box, std::string_view{"+"}, text::text_color::green);
				text::add_to_layout_box(state, contents, box, colonial_migration, text::text_color::green);
			} else {
				text::add_to_layout_box(state, contents, box, colonial_migration, text::text_color::red);
			}
			text::close_layout_box(contents, box);
		}
		{
			auto box = text::open_layout_box(contents);
			text::localised_format_box(state, contents, box, "pop_size_7");
			if(emigration >= 0) {
				text::add_to_layout_box(state, contents, box, std::string_view{"+"}, text::text_color::green);
				text::add_to_layout_box(state, contents, box, emigration, text::text_color::green);
			} else {
				text::add_to_layout_box(state, contents, box, emigration, text::text_color::red);
			}
			text::close_layout_box(contents, box);
		}
	}
};

class pop_location_text : public simple_text_element_base {
public:
	void on_update(sys::state& state) noexcept override {
		auto pop = retrieve<dcon::pop_id>(state, parent);
		auto loc = state.world.pop_get_province_from_pop_location(pop);
		set_text(state, text::produce_simple_string(state, state.world.province_get_name(loc)));
	}

};
class pop_militancy_text : public simple_text_element_base {
public:
	void on_update(sys::state& state) noexcept override {
		set_text(state, text::format_float(pop_demographics::get_militancy(state, retrieve<dcon::pop_id>(state, parent))));
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		describe_mil(state, contents, retrieve<dcon::pop_id>(state, parent));
	}
};
class pop_con_text : public simple_text_element_base {
public:
	void on_update(sys::state& state) noexcept override {
		set_text(state, text::format_float(pop_demographics::get_consciousness(state, retrieve<dcon::pop_id>(state, parent))));
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		describe_con(state, contents, retrieve<dcon::pop_id>(state, parent));
	}
};
class pop_literacy_text : public simple_text_element_base {
public:
	void on_update(sys::state& state) noexcept override {
		if(parent) {
			set_text(state, text::format_percentage(pop_demographics::get_literacy(state, retrieve<dcon::pop_id>(state, parent)), 2));
		}
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		describe_lit(state, contents, retrieve<dcon::pop_id>(state, parent));
	}
};
class pop_culture_text : public simple_text_element_base {
public:
	void on_update(sys::state& state) noexcept override {
		auto content = retrieve<dcon::pop_id>(state, parent);
		set_text(state, text::produce_simple_string(state, dcon::fatten(state.world, content).get_culture().get_name()));
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		describe_assimilation(state, contents, retrieve<dcon::pop_id>(state, parent));
	}
};

class pop_growth_indicator : public opaque_element_base {
public:
	int32_t get_icon_frame(sys::state& state) noexcept {
		auto content = retrieve<dcon::pop_id>(state, parent);

		// 0 == Going up
		// 1 == Staying same
		// 2 == Going down
		auto result = int64_t(demographics::get_monthly_pop_increase(state, content));
		if(result > 0) {
			return 0;
		} else if(result < 0) {
			return 2;
		} else {
			return 1;
		}
	}

	void on_update(sys::state& state) noexcept override {
		frame = get_icon_frame(state);
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		describe_growth(state, contents, retrieve<dcon::pop_id>(state, parent));
	}
};


enum class pop_list_sort : uint8_t {
	size,
	type,
	nationality,
	religion,
	location,
	mil,
	con,
	ideology,
	issues,
	unemployment,
	cash,
	life_needs,
	everyday_needs,
	luxury_needs,
	revoltrisk,
	change,
	literacy
};

class standard_pop_progress_bar : public progress_bar {
public:
	virtual float get_progress(sys::state& state, dcon::pop_id content) noexcept {
		return 0.f;
	}

	void on_update(sys::state& state) noexcept override {
		auto content = retrieve<dcon::pop_id>(state, parent);
		progress = get_progress(state, content);
	}

	void on_create(sys::state& state) noexcept override {
		base_data.position.x -= 14;
		base_data.position.y -= 12;
		base_data.size.y = 25;
		base_data.size.x = 13;
	}
};
class standard_pop_needs_progress_bar : public progress_bar {
public:
	virtual float get_progress(sys::state& state, dcon::pop_id content) noexcept {
		return 0.f;
	}

	void on_update(sys::state& state) noexcept override {
		auto content = retrieve<dcon::pop_id>(state, parent);
		progress = get_progress(state, content);
	}

	void on_create(sys::state& state) noexcept override {
		base_data.position.x -= 15;
		base_data.position.y -= 4;
		base_data.size.y = 20;
		base_data.size.x = 15;
	}
};

class pop_unemployment_progress_bar : public standard_pop_progress_bar {
public:
	float get_progress(sys::state& state, dcon::pop_id content) noexcept override {
		auto pfat_id = dcon::fatten(state.world, content);
		if(state.world.pop_type_get_has_unemployment(state.world.pop_get_poptype(content)))
			return (1 - pop_demographics::get_employment(state, pfat_id) / pfat_id.get_size());
		return 0.0f;
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		auto content = retrieve<dcon::pop_id>(state, parent);

		auto pfat_id = dcon::fatten(state.world, content);
		float un_empl = state.world.pop_type_get_has_unemployment(state.world.pop_get_poptype(content))
												? (1 - pop_demographics::get_employment(state, pfat_id) / pfat_id.get_size())
												: 0.0f;
		auto box = text::open_layout_box(contents, 0);
		text::localised_format_box(state, contents, box, std::string_view("unemployment"), text::substitution_map{});
		text::add_space_to_layout_box(state, contents, box);
		text::add_to_layout_box(state, contents, box, text::fp_percentage{un_empl});
		text::close_layout_box(contents, box);
	}
};
class pop_life_needs_progress_bar : public standard_pop_needs_progress_bar {
public:
	float get_progress(sys::state& state, dcon::pop_id content) noexcept override {
		return pop_demographics::get_life_needs(state, content);
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		auto content = retrieve<dcon::pop_id>(state, parent);

		auto fat_id = dcon::fatten(state.world, content);
		auto need = text::produce_simple_string(state, "life_needs");
		text::substitution_map sub;
		text::add_to_substitution_map(sub, text::variable_type::need, std::string_view(need));
		text::add_to_substitution_map(sub, text::variable_type::val, text::fp_one_place{ pop_demographics::get_life_needs(state, content) * 100.f});
		auto box = text::open_layout_box(contents, 0);
		text::localised_format_box(state, contents, box, std::string_view("getting_needs"), sub);
		text::close_layout_box(contents, box);
	}
};

class pop_everyday_needs_progress_bar : public standard_pop_needs_progress_bar {
public:
	float get_progress(sys::state& state, dcon::pop_id content) noexcept override {
		return pop_demographics::get_everyday_needs(state, content);
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		auto content = retrieve<dcon::pop_id>(state, parent);

		auto fat_id = dcon::fatten(state.world, content);
		auto need = text::produce_simple_string(state, "everyday_needs");
		text::substitution_map sub;
		text::add_to_substitution_map(sub, text::variable_type::need, std::string_view(need));
		text::add_to_substitution_map(sub, text::variable_type::val, text::fp_one_place{ pop_demographics::get_everyday_needs(state, content) * 100.f });
		auto box = text::open_layout_box(contents, 0);
		text::localised_format_box(state, contents, box, std::string_view("getting_needs"), sub);
		text::close_layout_box(contents, box);
	}
};

class pop_luxury_needs_progress_bar : public standard_pop_needs_progress_bar {
public:
	float get_progress(sys::state& state, dcon::pop_id content) noexcept override {
		return pop_demographics::get_luxury_needs(state, content);
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		auto content = retrieve<dcon::pop_id>(state, parent);

		auto fat_id = dcon::fatten(state.world, content);
		auto need = text::produce_simple_string(state, "luxury_needs");
		text::substitution_map sub;
		text::add_to_substitution_map(sub, text::variable_type::need, std::string_view(need));
		text::add_to_substitution_map(sub, text::variable_type::val, text::fp_one_place{ pop_demographics::get_luxury_needs(state, content) * 100.f });
		auto box = text::open_layout_box(contents, 0);
		text::localised_format_box(state, contents, box, std::string_view("getting_needs"), sub);
		text::close_layout_box(contents, box);
	}
};

class pop_issues_piechart : public demographic_piechart<dcon::pop_id, dcon::issue_option_id> {
protected:
	void for_each_demo(sys::state& state, std::function<void(dcon::issue_option_id)> fun) override {
		state.world.for_each_issue_option(fun);
	}

public:
	void on_create(sys::state& state) noexcept override {
		base_data.size.x = 28;
		base_data.size.y = 28;
		base_data.position.x -= 13;
		radius = 13;
	}
};
class pop_ideology_piechart : public demographic_piechart<dcon::pop_id, dcon::ideology_id> {
protected:
	void for_each_demo(sys::state& state, std::function<void(dcon::ideology_id)> fun) override {
		state.world.for_each_ideology(fun);
	}

public:
	void on_create(sys::state& state) noexcept override {
		base_data.size.x = 28;
		base_data.size.y = 28;
		base_data.position.x -= 13;
		radius = 13;
	}
};

using pop_left_side_data = std::variant< std::monostate, dcon::nation_id, dcon::state_instance_id, dcon::province_id>;

template<typename T>
class pop_left_side_button : public button_element_base {
public:
	void on_update(sys::state& state) noexcept override {
		T id = retrieve<T>(state, parent);
		if(state.ui_state.population_subwindow) {
			Cyto::Any filter_payload = pop_list_filter{};
			state.ui_state.population_subwindow->impl_get(state, filter_payload);
			auto filter = any_cast<pop_list_filter>(filter_payload);
			frame = std::holds_alternative<T>(filter) && std::get<T>(filter) == id ? 1 : 0;
		}
	}

	void button_action(sys::state& state) noexcept override {
		T id = retrieve<T>(state, parent);
		if(state.ui_state.population_subwindow) {
			Cyto::Any new_payload = pop_list_filter(id);
			state.ui_state.population_subwindow->impl_set(state, new_payload);
		}
		on_update(state);
	}
};
class pop_left_side_country_window : public window_element_base {
public:
	std::unique_ptr<element_base> make_child(sys::state& state, std::string_view name, dcon::gui_def_id id) noexcept override {
		if(name == "poplistbutton") {
			return make_element_by_type<pop_left_side_button<dcon::nation_id>>(state, id);
		} else if(name == "poplist_name") {
			return make_element_by_type<generic_name_text<dcon::nation_id>>(state, id);
		} else if(name == "poplist_numpops") {
			return make_element_by_type<nation_population_text>(state, id);
		} else if(name == "growth_indicator") {
			return make_element_by_type<nation_growth_indicator>(state, id);
		} else {
			return nullptr;
		}
	}
};

using pop_left_side_expand_action =  std::variant< std::monostate, dcon::state_instance_id, bool> ;

class pop_left_side_expand_button : public button_element_base {
public:
	void on_create(sys::state& state) noexcept override {
		button_element_base::on_create(state);
		set_button_text(state, "");
	}

	void on_update(sys::state& state) noexcept override {
		if(parent) {
			auto id = retrieve<dcon::state_instance_id>(state, parent);

			Cyto::Any payload = pop_left_side_expand_action(id);
			parent->impl_get(state, payload);
			frame = std::get<bool>(any_cast<pop_left_side_expand_action>(payload)) ? 1 : 0;
		}
	}

	void button_action(sys::state& state) noexcept override {
		if(parent) {
			auto id = retrieve<dcon::state_instance_id>(state, parent);
			if(state.ui_state.population_subwindow) {
				Cyto::Any new_payload = pop_left_side_expand_action(id);
				state.ui_state.population_subwindow->impl_set(state, new_payload);
			}
			on_update(state);
		}
	}
};

class pop_national_focus_button : public right_click_button_element_base {
public:
	int32_t get_icon_frame(sys::state& state) noexcept {
		auto content = retrieve<dcon::state_instance_id>(state, parent);
		return bool(state.world.state_instance_get_owner_focus(content).id)
								? state.world.state_instance_get_owner_focus(content).get_icon() - 1
								: 0;
	}

	void on_update(sys::state& state) noexcept override {
		auto content = retrieve<dcon::state_instance_id>(state, parent);
		disabled = true;
		state.world.for_each_national_focus([&](dcon::national_focus_id nfid) {
			disabled = command::can_set_national_focus(state, state.local_player_nation, content, nfid) ? false : disabled;
		});
		frame = get_icon_frame(state);
	}

	void button_action(sys::state& state) noexcept override;
	void button_right_action(sys::state& state) noexcept override {
		auto content = retrieve<dcon::state_instance_id>(state, parent);
		command::set_national_focus(state, state.local_player_nation, content, dcon::national_focus_id{});
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		auto box = text::open_layout_box(contents, 0);

		auto sid = retrieve<dcon::state_instance_id>(state, parent);
		auto fat_si = dcon::fatten(state.world, sid);
		text::add_to_layout_box(state, contents, box, sid);
		text::add_line_break_to_layout_box(state, contents, box);
		auto content = state.world.state_instance_get_owner_focus(sid);
		if(bool(content)) {
			auto fat_nf = dcon::fatten(state.world, content);
			text::add_to_layout_box(state, contents, box, state.world.national_focus_get_name(content), text::substitution_map{});
			text::add_line_break_to_layout_box(state, contents, box);
			auto color = text::text_color::white;
			if(fat_nf.get_promotion_type()) {
				//Is the NF not optimal? Recolor it
				if(fat_nf.get_promotion_type() == state.culture_definitions.clergy) {
					if((fat_si.get_demographics(demographics::to_key(state, fat_nf.get_promotion_type())) / fat_si.get_demographics(demographics::total)) > state.defines.max_clergy_for_literacy) {
						color = text::text_color::red;
					}
				} else if(fat_nf.get_promotion_type() == state.culture_definitions.bureaucrat) {
					if(province::state_admin_efficiency(state, fat_si.id) > state.defines.max_bureaucracy_percentage) {
						color = text::text_color::red;
					}
				}
				auto full_str = text::format_percentage(fat_si.get_demographics(demographics::to_key(state, fat_nf.get_promotion_type())) / fat_si.get_demographics(demographics::total));
				text::add_to_layout_box(state, contents, box, std::string_view(full_str), color);
			}
		}
		text::close_layout_box(contents, box);
		if(auto mid = state.world.national_focus_get_modifier(content);  mid) {
			modifier_description(state, contents, mid, 15);
		}
		text::add_line(state, contents, "alice_nf_controls");
	}
};

class pop_left_side_state_window : public window_element_base {
	province_colony_button* colonial_icon = nullptr;

public:
	std::unique_ptr<element_base> make_child(sys::state& state, std::string_view name, dcon::gui_def_id id) noexcept override {
		if(name == "poplistbutton") {
			return make_element_by_type<pop_left_side_button<dcon::state_instance_id>>(state, id);
		} else if(name == "poplist_name") {
			return make_element_by_type<state_name_text>(state, id);
		} else if(name == "poplist_numpops") {
			return make_element_by_type<popwin_state_population>(state, id);
		} else if(name == "colonial_state_icon") {
			auto ptr = make_element_by_type<province_colony_button>(state, id);
			colonial_icon = ptr.get();
			return ptr;
		} else if(name == "state_focus") {
			return make_element_by_type<pop_national_focus_button>(state, id);
		} else if(name == "expand") {
			return make_element_by_type<pop_left_side_expand_button>(state, id);
		} else if(name == "growth_indicator") {
			return make_element_by_type<state_growth_indicator>(state, id);
		} else {
			return nullptr;
		}
	}

	void on_update(sys::state& state) noexcept override {
		auto content = retrieve<dcon::state_instance_id>(state, parent);
		colonial_icon->set_visible(state, state.world.province_get_is_colonial(state.world.state_instance_get_capital(content)));
	}
};
class pop_left_side_province_window : public window_element_base {
public:
	std::unique_ptr<element_base> make_child(sys::state& state, std::string_view name, dcon::gui_def_id id) noexcept override {
		if(name == "poplistbutton") {
			return make_element_by_type<pop_left_side_button<dcon::province_id>>(state, id);
		} else if(name == "poplist_name") {
			return make_element_by_type<generic_name_text<dcon::province_id>>(state, id);
		} else if(name == "poplist_numpops") {
			return make_element_by_type<province_population_text>(state, id);
		} else if(name == "growth_indicator") {
			return make_element_by_type<province_growth_indicator>(state, id);
		} else {
			return nullptr;
		}
	}
};

class pop_left_side_item : public listbox_row_element_base<pop_left_side_data> {
	pop_left_side_country_window* country_window = nullptr;
	pop_left_side_state_window* state_window = nullptr;
	pop_left_side_province_window* province_window = nullptr;

public:
	void on_create(sys::state& state) noexcept override {
		listbox_row_element_base<pop_left_side_data>::on_create(state);

		auto ptr1 = make_element_by_type<pop_left_side_country_window>(state,
				state.ui_state.defs_by_name.find(state.lookup_key("poplistitem_country"))->second.definition);
		country_window = ptr1.get();
		add_child_to_back(std::move(ptr1));

		auto ptr2 = make_element_by_type<pop_left_side_state_window>(state,
				state.ui_state.defs_by_name.find(state.lookup_key("poplistitem_state"))->second.definition);
		state_window = ptr2.get();
		add_child_to_back(std::move(ptr2));

		auto ptr3 = make_element_by_type<pop_left_side_province_window>(state,
				state.ui_state.defs_by_name.find(state.lookup_key("poplistitem_province"))->second.definition);
		province_window = ptr3.get();
		add_child_to_back(std::move(ptr3));
		// After this, the widget will be immediately set by the parent
	}

	void on_update(sys::state& state) noexcept override {
		country_window->set_visible(state, std::holds_alternative<dcon::nation_id>(content));
		state_window->set_visible(state, std::holds_alternative<dcon::state_instance_id>(content));
		province_window->set_visible(state, std::holds_alternative<dcon::province_id>(content));
	}

	message_result get(sys::state& state, Cyto::Any& payload) noexcept override {
		if(payload.holds_type<pop_left_side_data>()) {
			payload.emplace<pop_left_side_data>(content);
			return message_result::consumed;
		} else if(payload.holds_type<dcon::province_id>()) {
			if(std::holds_alternative<dcon::province_id>(content))
				payload.emplace<dcon::province_id>(std::get<dcon::province_id>(content));
			return message_result::consumed;
		} else if(payload.holds_type<dcon::state_instance_id>()) {
			if(std::holds_alternative<dcon::state_instance_id>(content))
				payload.emplace<dcon::state_instance_id>(std::get<dcon::state_instance_id>(content));
			return message_result::consumed;
		} else if(payload.holds_type<dcon::nation_id>()) {
			if(std::holds_alternative<dcon::nation_id>(content))
				payload.emplace<dcon::nation_id>(std::get<dcon::nation_id>(content));
			return message_result::consumed;
		}
		return listbox_row_element_base<pop_left_side_data>::get(state, payload);
	}
};

class pop_left_side_listbox : public listbox_element_base<pop_left_side_item, pop_left_side_data> {
protected:
	std::string_view get_row_element_name() override {
		return "pop_left_side_list_base_window";
	}
};

template<typename T>
class pop_distribution_plupp : public tinted_image_element_base {
public:
	void on_update(sys::state& state) noexcept override {
		color = ogl::get_ui_color<T>(state, retrieve<T>(state, parent));
	}
};

// Adds up how much of the population in pop_list goes to each option. weights is indexed by the id of the option.
template<typename T>
void collect_pop_distribution(sys::state& state, std::vector<dcon::pop_id> const& pop_list, std::vector<float>& weights) {
	auto add = [&](T id, float value) {
		if(id)
			weights[size_t(id.index())] += value;
	};
	if constexpr(std::is_same_v<T, dcon::issue_option_id>) {
		weights.assign(size_t(state.world.issue_option_size()), 0.0f);
		for(auto iopt : state.world.in_issue_option) {
			auto key = pop_demographics::to_key(state, iopt);
			for(auto pop_id : pop_list)
				add(iopt, pop_demographics::get_demo(state, pop_id, key) * state.world.pop_get_size(pop_id));
		}
	} else if constexpr(std::is_same_v<T, dcon::ideology_id>) {
		weights.assign(size_t(state.world.ideology_size()), 0.0f);
		for(auto iopt : state.world.in_ideology) {
			auto key = pop_demographics::to_key(state, iopt);
			for(auto pop_id : pop_list)
				add(iopt, pop_demographics::get_demo(state, pop_id, key) * state.world.pop_get_size(pop_id));
		}
	} else if constexpr(std::is_same_v<T, dcon::political_party_id>) {
		weights.assign(size_t(state.world.political_party_size()), 0.0f);
		for(auto pop_id : pop_list) {
			auto prov_id = state.world.pop_get_province_from_pop_location(pop_id);
			if(state.world.province_get_is_colonial(prov_id))
				continue;
			auto owner = state.world.province_get_nation_from_province_ownership(prov_id);
			auto tag = state.world.nation_get_identity_from_identity_holder(owner);
			auto start = state.world.national_identity_get_political_party_first(tag).id.index();
			auto end = start + state.world.national_identity_get_political_party_count(tag);
			for(int32_t i = start; i < end; i++) {
				auto pid = T(typename T::value_base_t(i));
				if(politics::political_party_is_active(state, owner, pid))
					add(pid, politics::party_total_support(state, pop_id, pid, owner, prov_id));
			}
		}
	} else if constexpr(std::is_same_v<T, dcon::culture_id>) {
		weights.assign(size_t(state.world.culture_size()), 0.0f);
		for(auto pop_id : pop_list)
			add(state.world.pop_get_culture(pop_id), state.world.pop_get_size(pop_id));
	} else if constexpr(std::is_same_v<T, dcon::religion_id>) {
		weights.assign(size_t(state.world.religion_size()), 0.0f);
		for(auto pop_id : pop_list)
			add(state.world.pop_get_religion(pop_id), state.world.pop_get_size(pop_id));
	} else if constexpr(std::is_same_v<T, dcon::pop_type_id>) {
		weights.assign(size_t(state.world.pop_type_size()), 0.0f);
		for(auto pop_id : pop_list)
			add(state.world.pop_get_poptype(pop_id), state.world.pop_get_size(pop_id));
	}
}

// The window that holds the chart fills it, see pop_distribution_window.
template<typename T>
class pop_distribution_piechart : public piechart<T> {
public:
	void on_create(sys::state& state) noexcept override {
		piechart<T>::on_create(state);
		// piechart<T>::base_data.position.x -= piechart<T>::base_data.size.x;
		piechart<T>::base_data.position.x -= 17;
		piechart<T>::radius = float(piechart<T>::base_data.size.x);
		piechart<T>::base_data.size.x *= 2;
		piechart<T>::base_data.size.y *= 2;
	}
};

// Zombie's generic_name_text does not provide an overload for pop_type_id.
// Resolve profession labels using the same localized name lookup as native demographics.
class classic_pop_profession_name_text : public simple_text_element_base {
public:
	void on_update(sys::state& state) noexcept override {
		auto content = retrieve<dcon::pop_type_id>(state, parent);
		if(content) {
			set_text(state, text::produce_simple_string(state, state.world.pop_type_get_name(content)));
		} else {
			set_text(state, std::string{});
		}
	}
};

template<typename T>
class pop_distribution_item : public listbox_row_element_base<std::pair<T, float>> {
	element_base* title_text = nullptr;
	simple_text_element_base* value_text = nullptr;

public:
	std::unique_ptr<element_base> make_child(sys::state& state, std::string_view name, dcon::gui_def_id id) noexcept override {
		if(name == "legend_color") {
			return make_element_by_type<pop_distribution_plupp<T>>(state, id);
		} else if(name == "legend_title") {
			if constexpr(std::is_same_v<T, dcon::pop_type_id>) {
				return make_element_by_type<classic_pop_profession_name_text>(state, id);
			} else {
				return make_element_by_type<generic_name_text<T>>(state, id);
			}
		} else if(name == "legend_value") {
			auto ptr = make_element_by_type<simple_text_element_base>(state, id);
			value_text = ptr.get();
			return ptr;
		} else {
			return nullptr;
		}
	}

	void on_update(sys::state& state) noexcept override {
		value_text->set_text(state, text::format_percentage(listbox_row_element_base<std::pair<T, float>>::content.second, 1));
	}

	message_result get(sys::state& state, Cyto::Any& payload) noexcept override {
		if(payload.holds_type<T>()) {
			payload.emplace<T>(listbox_row_element_base<std::pair<T, float>>::content.first);
			return message_result::consumed;
		}
		return listbox_row_element_base<std::pair<T, float>>::get(state, payload);
	}
};

template<typename T>
class pop_distribution_listbox : public listbox_element_base<pop_distribution_item<T>, std::pair<T, float>> {
public:
	std::string_view get_row_element_name() override {
		return "pop_legend_item";
	}
};

template<typename T>
class pop_distribution_window : public window_element_base {
	pop_distribution_listbox<T>* distrib_listbox = nullptr;
	pop_distribution_piechart<T>* distrib_chart = nullptr;
	std::vector<float> weights;

public:
	std::unique_ptr<element_base> make_child(sys::state& state, std::string_view name, dcon::gui_def_id id) noexcept override {
		if(name == "item_name") {
			auto ptr = make_element_by_type<simple_text_element_base>(state, id);
			if constexpr(std::is_same_v<T, dcon::issue_option_id>) {
				ptr->set_text(state, text::produce_simple_string(state, "dominant_issues_disttitle"));
			} else if constexpr(std::is_same_v<T, dcon::culture_id>) {
				ptr->set_text(state, text::produce_simple_string(state, "nationality_disttitle"));
			} else if constexpr(std::is_same_v<T, dcon::ideology_id>) {
				ptr->set_text(state, text::produce_simple_string(state, "ideology_disttitle"));
			} else if constexpr(std::is_same_v<T, dcon::religion_id>) {
				ptr->set_text(state, text::produce_simple_string(state, "religion_disttitle"));
			} else if constexpr(std::is_same_v<T, dcon::pop_type_id>) {
				ptr->set_text(state, text::produce_simple_string(state, "workforce_disttitle"));
			} else if constexpr(std::is_same_v<T, dcon::political_party_id>) {
				ptr->set_text(state, text::produce_simple_string(state, "electorate_disttitle"));
			}
			return ptr;
		} else if(name == "chart") {
			auto ptr = make_element_by_type<pop_distribution_piechart<T>>(state, id);
			distrib_chart = ptr.get();
			return ptr;
		} else if(name == "member_names") {
			auto ptr = make_element_by_type<pop_distribution_listbox<T>>(state, id);
			distrib_listbox = ptr.get();
			return ptr;
		} else {
			return nullptr;
		}
	}
	void on_update(sys::state& state) noexcept override {
		if(!parent || !distrib_listbox)
			return;

		collect_pop_distribution<T>(state, get_pop_window_list(state), weights);

		std::vector<std::pair<T, float>> sorted_distrib{};
		auto total = 0.f;
		for(size_t i = 0; i < weights.size(); ++i) {
			if(weights[i] > 0.f) {
				sorted_distrib.emplace_back(T(typename T::value_base_t(i)), weights[i]);
				total += weights[i];
			}
		}
		std::sort(sorted_distrib.begin(), sorted_distrib.end(), [](std::pair<T, float> const& a, std::pair<T, float> const& b) {
			if(a.second != b.second)
				return a.second > b.second;
			return a.first.index() < b.first.index();
		});

		if(distrib_chart) {
			distrib_chart->distribution.clear();
			for(auto const& e : sorted_distrib)
				distrib_chart->distribution.emplace_back(e.first, e.second);
			distrib_chart->update_chart(state);
		}

		distrib_listbox->row_contents.clear();
		for(auto const& e : sorted_distrib)
			distrib_listbox->row_contents.emplace_back(e.first, e.second / total);
		distrib_listbox->update(state);
	}
};

// Zombie uses its native POP-details implementation, including POP budget.
using pop_details_data = std::variant<std::monostate, dcon::pop_id>;

class pop_details_icon : public image_element_base {
public:
	void on_update(sys::state& state) noexcept override {
		auto content = retrieve<dcon::pop_id>(state, parent);
		auto fat_id = dcon::fatten(state.world, state.world.pop_get_poptype(content));
		frame = int32_t(fat_id.get_sprite() - 1);
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		auto content = retrieve<dcon::pop_id>(state, parent);
		auto name = state.world.pop_type_get_name(state.world.pop_get_poptype(content));
		auto box = text::open_layout_box(contents, 0);
		text::add_to_layout_box(state, contents, box, name);
		text::close_layout_box(contents, box);
	}
};

class show_pop_detail_button : public button_element_base {
	void button_action(sys::state& state) noexcept override {
		auto content = retrieve<dcon::pop_id>(state, parent);
		Cyto::Any dt_payload = pop_details_data(content);
		state.ui_state.population_subwindow->impl_set(state, dt_payload);
	}
};

class pop_item : public listbox_row_element_base<dcon::pop_id> {
public:
	std::unique_ptr<element_base> make_child(sys::state& state, std::string_view name, dcon::gui_def_id id) noexcept override {
		if(name == "pops_pop_entry_bg") {
			return make_element_by_type<show_pop_detail_button>(state, id);
		} else if(name == "pop_size") {
			return make_element_by_type<pop_size_text>(state, id);
		} else if(name == "pop_nation") {
			return make_element_by_type<pop_culture_text>(state, id);
		} else if(name == "pop_location") {
			return make_element_by_type<pop_location_text>(state, id);
		} else if(name == "pop_mil") {
			return make_element_by_type<pop_militancy_text>(state, id);
		} else if(name == "pop_con") {
			return make_element_by_type<pop_con_text>(state, id);
		} else if(name == "pop_type") {
			return make_element_by_type<pop_details_icon>(state, id);
		} else if(name == "pop_religion") {
			return make_element_by_type<popwin_religion_type>(state, id);
		} else if(name == "pop_ideology") {
			return make_element_by_type<pop_ideology_piechart>(state, id);
		} else if(name == "pop_issues") {
			return make_element_by_type<pop_issues_piechart>(state, id);
		} else if(name == "pop_unemployment_bar") {
			return make_element_by_type<pop_unemployment_progress_bar>(state, id);
		} else if(name == "pop_revolt") {
			return make_element_by_type<pop_revolt_faction>(state, id);
		} else if(name == "pop_movement_social") {
			return make_element_by_type<pop_movement_social>(state, id);
		} else if(name == "pop_movement_political") {
			return make_element_by_type<pop_movement_political>(state, id);
		} else if(name == "pop_movement_flag") {
			return make_element_by_type<pop_movement_flag>(state, id);
		} else if(name == "pop_cash") {
			return make_element_by_type<pop_cash_reserve_text>(state, id);
		} else if(name == "lifeneed_progress") {
			return make_element_by_type<pop_life_needs_progress_bar>(state, id);
		} else if(name == "eveneed_progress") {
			return make_element_by_type<pop_everyday_needs_progress_bar>(state, id);
		} else if(name == "luxneed_progress") {
			return make_element_by_type<pop_luxury_needs_progress_bar>(state, id);
		} else if(name == "growth_indicator") {
			return make_element_by_type<pop_growth_indicator>(state, id);
		} else if(name == "pop_literacy") {
			return make_element_by_type<pop_literacy_text>(state, id);
		} else {
			return nullptr;
		}
	};

	message_result get(sys::state& state, Cyto::Any& payload) noexcept override {
		if(payload.holds_type<dcon::religion_id>()) {
			payload.emplace<dcon::religion_id>(state.world.pop_get_religion(content));
			return message_result::consumed;
		} else if(payload.holds_type<dcon::pop_type_id>()) {
			payload.emplace<dcon::pop_type_id>(state.world.pop_get_poptype(content).id);
			return message_result::consumed;
		}
		return listbox_row_element_base<dcon::pop_id>::get(state, payload);
	}
};
class pop_listbox : public listbox_element_base<pop_item, dcon::pop_id> {
protected:
	std::string_view get_row_element_name() override {
		return "popinfomember_popview";
	}
};

typedef std::variant< std::monostate, dcon::pop_type_id, bool> pop_filter_data;
class pop_filter_button : public generic_settable_element<button_element_base, dcon::pop_type_id> {
public:
	void on_update(sys::state& state) noexcept override {
		frame = int32_t(state.world.pop_type_get_sprite(content) - 1);
	}

	void button_action(sys::state& state) noexcept override {
		if(parent) {
			Cyto::Any payload = pop_filter_data(content);
			parent->impl_set(state, payload);
		}
	}

	void render(sys::state& state, int32_t x, int32_t y) noexcept override {
		bool is_gray = false;
		if(parent) {
			Cyto::Any payload = pop_filter_data(content);
			parent->impl_get(state, payload);
			is_gray = !std::get<bool>(any_cast<pop_filter_data>(payload));
		}

		assert(base_data.get_element_type() == element_type::button);
		auto gid = base_data.data.button.button_image;
		// TODO: More elements defaults?
		if(gid) {
			auto& gfx_def = state.ui_defs.gfx[gid];
			if(gfx_def.primary_texture_handle) {
				assert(gfx_def.number_of_frames > 1);
				ogl::render_subsprite(state, get_color_modification(this == state.ui_state.under_mouse, is_gray, interactable), frame,
					gfx_def.number_of_frames, float(x), float(y), float(base_data.size.x), float(base_data.size.y),
					ogl::get_texture_handle(state, gfx_def.primary_texture_handle, gfx_def.is_partially_transparent()),
					base_data.get_rotation(), gfx_def.is_vertically_flipped(),
					state.world.locale_get_native_rtl(state.font_collection.get_current_locale()));
			}
		}
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		auto box = text::open_layout_box(contents, 0);
		auto pop_fat_id = dcon::fatten(state.world, content);

		//check if the pop is growing or not and change the text accordingly
		text::substitution_map sub;
		text::add_to_substitution_map(sub, text::variable_type::val, text::pretty_integer{ int32_t(state.world.nation_get_demographics(state.local_player_nation, demographics::to_key(state, content)))});
		text::add_to_substitution_map(sub, text::variable_type::who, pop_fat_id.get_name());
		text::add_to_substitution_map(sub, text::variable_type::where, state.local_player_nation);
		text::localised_format_box(state, contents, box, std::string_view("pop_size_info_on_sel"), sub);
		text::close_layout_box(contents, box);
	}
};

// Share of the selected country, state or province that works in one profession.
// It does not depend on the filter buttons, so all the professions can be compared at a glance.
class pop_type_share_text : public simple_text_element_base {
public:
	static constexpr int16_t text_width = 37;
	dcon::pop_type_id type{};

	void on_create(sys::state& state) noexcept override {
		base_data.size.x = text_width;
		base_data.data.text.border_size = xy_pair{ 0, 0 };
		base_data.data.text.flags = uint16_t((base_data.data.text.flags & ~text_base_data::alignment_mask) | uint16_t(alignment::centered));
		simple_text_element_base::on_create(state);
	}

	void on_update(sys::state& state) noexcept override {
		if(!parent)
			return;
		Cyto::Any payload = pop_list_filter{};
		parent->impl_get(state, payload);
		auto filter = any_cast<pop_list_filter>(payload);

		auto const key = demographics::to_key(state, type);
		float amount = 0.0f;
		float total = 0.0f;
		if(std::holds_alternative<dcon::province_id>(filter)) {
			auto p = std::get<dcon::province_id>(filter);
			amount = state.world.province_get_demographics(p, key);
			total = state.world.province_get_demographics(p, demographics::total);
		} else if(std::holds_alternative<dcon::state_instance_id>(filter)) {
			auto s = std::get<dcon::state_instance_id>(filter);
			amount = state.world.state_instance_get_demographics(s, key);
			total = state.world.state_instance_get_demographics(s, demographics::total);
		} else {
			auto n = std::holds_alternative<dcon::nation_id>(filter) ? std::get<dcon::nation_id>(filter) : state.local_player_nation;
			amount = state.world.nation_get_demographics(n, key);
			total = state.world.nation_get_demographics(n, demographics::total);
		}

		auto const share = total > 0.0f ? amount / total : 0.0f;
		if(share <= 0.0f)
			set_text(state, "0%");
		else if(share < 0.001f)
			set_text(state, "<0.1%");
		else if(share >= 0.9995f)
			set_text(state, "100%");
		else
			set_text(state, text::format_percentage(share, 1));
	}
};

class pop_filter_select_action {
public:
	bool value;
};
template<bool B>
class pop_filter_select_button : public button_element_base {
public:
	void button_action(sys::state& state) noexcept override {
		if(parent) {
			Cyto::Any payload = pop_filter_select_action{B};
			parent->impl_set(state, payload);
		}
	}
};

template<pop_list_sort Sort>
class pop_sort_button : public button_element_base {
public:
	void button_action(sys::state& state) noexcept override {
		if(parent) {
			Cyto::Any payload = Sort;
			parent->impl_set(state, payload);
		}
	}

	tooltip_behavior has_tooltip(sys::state& state) noexcept override {
		return tooltip_behavior::variable_tooltip;
	}

	void update_tooltip(sys::state& state, int32_t x, int32_t y, text::columnar_layout& contents) noexcept override {
		// if(Sort == pop_list_sort::size || Sort == pop_list_sort::type || Sort == pop_list_sort::nationality || Sort ==
		// pop_list_sort::religion || Sort == pop_list_sort::location) { return; }
		auto box = text::open_layout_box(contents, 0);
		switch(Sort) {
		case pop_list_sort::literacy:
			text::localised_format_box(state, contents, box, std::string_view("popv_sort_by_lit"), text::substitution_map{});
			break;
		case pop_list_sort::change:
			text::localised_format_box(state, contents, box, std::string_view("popv_sort_by_change"), text::substitution_map{});
			break;
		case pop_list_sort::revoltrisk:
			text::localised_format_box(state, contents, box, std::string_view("popv_sort_by_rr"), text::substitution_map{});
			break;
		case pop_list_sort::luxury_needs:
			text::localised_format_box(state, contents, box, std::string_view("popv_sort_by_luxury"), text::substitution_map{});
			break;
		case pop_list_sort::everyday_needs:
			text::localised_format_box(state, contents, box, std::string_view("popv_sort_by_every"), text::substitution_map{});
			break;
		case pop_list_sort::life_needs:
			text::localised_format_box(state, contents, box, std::string_view("popv_sort_by_life"), text::substitution_map{});
			break;
		case pop_list_sort::cash:
			text::localised_format_box(state, contents, box, std::string_view("popv_sort_by_cash"), text::substitution_map{});
			break;
		case pop_list_sort::unemployment:
			text::localised_format_box(state, contents, box, std::string_view("popv_sort_by_unemployment"), text::substitution_map{});
			break;
		case pop_list_sort::issues:
			text::localised_format_box(state, contents, box, std::string_view("popv_sort_by_iss"), text::substitution_map{});
			break;
		case pop_list_sort::ideology:
			text::localised_format_box(state, contents, box, std::string_view("popv_sort_by_ide"), text::substitution_map{});
			break;
		case pop_list_sort::mil:
			text::localised_format_box(state, contents, box, std::string_view("popv_sort_by_mil"), text::substitution_map{});
			break;
		case pop_list_sort::con:
			text::localised_format_box(state, contents, box, std::string_view("popv_sort_by_con"), text::substitution_map{});
			break;
		default:
			// text::add_to_layout_box(state, contents, box, std::string_view("Not sure how you got here but have a UwU"));
			break;
		}
		text::close_layout_box(contents, box);
	}
};

class population_window : public window_element_base {
private:
	pop_listbox* country_pop_listbox = nullptr;
	pop_left_side_listbox* left_side_listbox = nullptr;
	pop_list_filter filter = std::monostate{};
	element_base* details_win = nullptr;
	element_base* nf_win = nullptr;
	std::vector<element_base*> dist_windows;
	// Whether or not to show provinces below the state element in the listbox!
	ankerl::unordered_dense::map<dcon::state_instance_id::value_base_t, bool> view_expanded_state;
	std::vector<bool> pop_filters;
	dcon::state_instance_id focus_state{};
	pop_list_sort sort = pop_list_sort::size;
	bool sort_ascend = true;

	// The text under the profession icons uses the font of the percentages in the distribution lists.
	dcon::gui_def_id find_share_text_definition(sys::state& state) {
		auto it = state.ui_state.defs_by_name.find(state.lookup_key("pop_legend_item"));
		if(it == state.ui_state.defs_by_name.end())
			return dcon::gui_def_id{};
		auto const& row = state.ui_defs.gui[it->second.definition];
		if(row.get_element_type() != element_type::window)
			return dcon::gui_def_id{};
		for(uint32_t i = 0; i < row.data.window.num_children; ++i) {
			auto child = dcon::gui_def_id(dcon::gui_def_id::value_base_t(i + row.data.window.first_child.index()));
			auto const& def = state.ui_defs.gui[child];
			if(def.get_element_type() == element_type::text && state.to_string_view(def.name) == "legend_value")
				return child;
		}
		return dcon::gui_def_id{};
	}

	void update_pop_list(sys::state& state) {
		country_pop_listbox->row_contents.clear();

		auto nation_id = std::holds_alternative<dcon::nation_id>(filter) ? std::get<dcon::nation_id>(filter) : state.local_player_nation;
		std::vector<dcon::state_instance_id> state_list{};
		for(auto si : state.world.nation_get_state_ownership(nation_id))
			state_list.push_back(si.get_state().id);

		std::vector<dcon::province_id> province_list{};
		for(auto& state_id : state_list) {
			if(std::holds_alternative<dcon::state_instance_id>(filter) && std::get<dcon::state_instance_id>(filter) != state_id)
				continue;
			auto fat_id = dcon::fatten(state.world, state_id);
			province::for_each_province_in_state_instance(state, fat_id, [&](dcon::province_id id) { province_list.push_back(id); });
		}

		for(auto& province_id : province_list) {
			if(std::holds_alternative<dcon::province_id>(filter) && std::get<dcon::province_id>(filter) != province_id)
				continue;
			auto fat_id = dcon::fatten(state.world, province_id);
			fat_id.for_each_pop_location_as_province([&](dcon::pop_location_id id) {
				// Apply pop filters properly...
				auto pop_id = state.world.pop_location_get_pop(id);
				auto pt_id = state.world.pop_get_poptype(pop_id);
				if(pop_filters[dcon::pop_type_id::value_base_t(pt_id.id.index())])
					country_pop_listbox->row_contents.push_back(pop_id);
			});
		}
	}

	void sort_pop_list(sys::state& state) {
		std::function<bool(dcon::pop_id, dcon::pop_id)> fn;
		switch(sort) {
		case pop_list_sort::type:
			fn = [&](dcon::pop_id a, dcon::pop_id b) {
				auto a_fat_id = dcon::fatten(state.world, a);
				auto b_fat_id = dcon::fatten(state.world, b);
				return a_fat_id.get_poptype().id.index() < b_fat_id.get_poptype().id.index();
			};
			break;
		case pop_list_sort::size:
			fn = [&](dcon::pop_id a, dcon::pop_id b) {
				auto a_fat_id = dcon::fatten(state.world, a);
				auto b_fat_id = dcon::fatten(state.world, b);
				return a_fat_id.get_size() > b_fat_id.get_size();
			};
			break;
		case pop_list_sort::con:
			fn = [&](dcon::pop_id a, dcon::pop_id b) {
				return pop_demographics::get_consciousness(state, a) > pop_demographics::get_consciousness(state, b);
			};
			break;
		case pop_list_sort::mil:
			fn = [&](dcon::pop_id a, dcon::pop_id b) {
				return pop_demographics::get_militancy(state, a) > pop_demographics::get_militancy(state, b);
			};
			break;
		case pop_list_sort::religion:
			fn = [&](dcon::pop_id a, dcon::pop_id b) {
				auto a_fat_id = dcon::fatten(state.world, a);
				auto b_fat_id = dcon::fatten(state.world, b);
				return text::get_name_as_string(state, a_fat_id.get_religion()) < text::get_name_as_string(state, b_fat_id.get_religion());
			};
			break;
		case pop_list_sort::nationality:
			fn = [&](dcon::pop_id a, dcon::pop_id b) {
				auto a_fat_id = dcon::fatten(state.world, a);
				auto b_fat_id = dcon::fatten(state.world, b);
				return text::get_name_as_string(state, a_fat_id.get_culture()) < text::get_name_as_string(state, b_fat_id.get_culture());
			};
			break;
		case pop_list_sort::location:
			fn = [&](dcon::pop_id a, dcon::pop_id b) {
				auto a_fat_id = dcon::fatten(state.world, a);
				auto b_fat_id = dcon::fatten(state.world, b);
				return text::get_name_as_string(state, a_fat_id.get_province_from_pop_location()) < text::get_name_as_string(state, b_fat_id.get_province_from_pop_location());
			};
			break;
		case pop_list_sort::cash:
			fn = [&](dcon::pop_id a, dcon::pop_id b) {
				auto a_fat_id = dcon::fatten(state.world, a);
				auto b_fat_id = dcon::fatten(state.world, b);
				return a_fat_id.get_savings() > b_fat_id.get_savings();
			};
			break;
		case pop_list_sort::unemployment:
			fn = [&](dcon::pop_id a, dcon::pop_id b) {
				auto a_fat_id = dcon::fatten(state.world, a);
				auto b_fat_id = dcon::fatten(state.world, b);
				return pop_demographics::get_employment(state, a) / a_fat_id.get_size() < pop_demographics::get_employment(state, b) / b_fat_id.get_size();
			};
			break;
		case pop_list_sort::ideology:
			fn = [&](dcon::pop_id a, dcon::pop_id b) {
				auto a_fat_id = dcon::fatten(state.world, a);
				auto b_fat_id = dcon::fatten(state.world, b);
				return a_fat_id.get_dominant_ideology().id.index() < b_fat_id.get_dominant_ideology().id.index();
			};
			break;
		case pop_list_sort::issues:
			fn = [&](dcon::pop_id a, dcon::pop_id b) {
				auto a_fat_id = dcon::fatten(state.world, a);
				auto b_fat_id = dcon::fatten(state.world, b);
				return a_fat_id.get_dominant_issue_option().id.index() < b_fat_id.get_dominant_issue_option().id.index();
			};
			break;
		case pop_list_sort::life_needs:
			fn = [&](dcon::pop_id a, dcon::pop_id b) {
				return pop_demographics::get_life_needs(state, a) > pop_demographics::get_life_needs(state, b);
			};
			break;
		case pop_list_sort::everyday_needs:
			fn = [&](dcon::pop_id a, dcon::pop_id b) {
				return pop_demographics::get_everyday_needs(state, a) > pop_demographics::get_everyday_needs(state, b);
			};
			break;
		case pop_list_sort::luxury_needs:
			fn = [&](dcon::pop_id a, dcon::pop_id b) {
				return pop_demographics::get_luxury_needs(state, a) > pop_demographics::get_luxury_needs(state, b);
			};
			break;
		case pop_list_sort::literacy:
			fn = [&](dcon::pop_id a, dcon::pop_id b) {
				return pop_demographics::get_literacy(state, a) > pop_demographics::get_literacy(state, b);
			};
			break;
		case pop_list_sort::revoltrisk:
			fn = [&](dcon::pop_id a, dcon::pop_id b) {
				auto a_fat_id = dcon::fatten(state.world, a);
				auto b_fat_id = dcon::fatten(state.world, b);
				auto a_reb = a_fat_id.get_rebel_faction_from_pop_rebellion_membership();
				auto b_reb = b_fat_id.get_rebel_faction_from_pop_rebellion_membership();
				auto a_mov = a_fat_id.get_movement_from_pop_movement_membership();
				auto b_mov = b_fat_id.get_movement_from_pop_movement_membership();
				if(a_reb || b_reb) {
					return a_reb ? (b_reb ? a_reb.id.index() > b_reb.id.index() : true) : false;
				} else if(a_mov || b_mov) {
					return a_mov ? (b_mov ? a_mov.id.index() > b_mov.id.index() : true) : false;
				} else {
					return a_fat_id.id.index() > b_fat_id.id.index();
				}
			};
			break;
		case pop_list_sort::change:
			fn = [&](dcon::pop_id a, dcon::pop_id b) {
				auto a_fat_id = dcon::fatten(state.world, a);
				auto b_fat_id = dcon::fatten(state.world, b);
				return demographics::get_monthly_pop_increase(state, a_fat_id.id) > demographics::get_monthly_pop_increase(state, b_fat_id.id);
			};
			break;
		}
		std::stable_sort(country_pop_listbox->row_contents.begin(), country_pop_listbox->row_contents.end(),
				[&](dcon::pop_id a, dcon::pop_id b) {
					return fn(a, b);
				});
		if(!sort_ascend) {
			std::reverse(country_pop_listbox->row_contents.begin(), country_pop_listbox->row_contents.end());
		}
	}

	void populate_left_side_list(sys::state& state) {
		auto nation_id =
				std::holds_alternative<dcon::nation_id>(filter) ? std::get<dcon::nation_id>(filter) : state.local_player_nation;

		// & then populate the separate, left side listbox
		left_side_listbox->row_contents.push_back(pop_left_side_data(nation_id));

		// States are sorted by total population
		std::vector<dcon::state_instance_id> state_list;
		for(auto si : state.world.nation_get_state_ownership(nation_id))
			state_list.push_back(si.get_state().id);
		std::sort(state_list.begin(), state_list.end(), [&](dcon::state_instance_id a, dcon::state_instance_id b) {
			// Colonial states go last
			if(state.world.province_get_is_colonial(state.world.state_instance_get_capital(a)) !=
					state.world.province_get_is_colonial(state.world.state_instance_get_capital(b)))
				return !state.world.province_get_is_colonial(state.world.state_instance_get_capital(a));
			return state.world.state_instance_get_demographics(a, demographics::total) >
						 state.world.state_instance_get_demographics(b, demographics::total);
		});

		std::vector<dcon::province_id> province_list;
		for(auto const state_id : state_list) {
			left_side_listbox->row_contents.push_back(pop_left_side_data(state_id));
			// Provinces are sorted by total population too
			province_list.clear();
			auto fat_id = dcon::fatten(state.world, state_id);
			province::for_each_province_in_state_instance(state, fat_id, [&](dcon::province_id id) { province_list.push_back(id); });
			std::sort(province_list.begin(), province_list.end(), [&](dcon::province_id a, dcon::province_id b) {
				return state.world.province_get_demographics(a, demographics::total) >
							 state.world.province_get_demographics(b, demographics::total);
			});
			// Only put if the state is "expanded"
			if(view_expanded_state[dcon::state_instance_id::value_base_t(state_id.index())] == true)
				for(auto const province_id : province_list)
					left_side_listbox->row_contents.push_back(pop_left_side_data(province_id));
		}
	}

public:
	void on_create(sys::state& state) noexcept override {
		window_element_base::on_create(state);
		set_visible(state, false);

		{
			auto win1 = make_element_by_type<pop_distribution_window<dcon::pop_type_id>>(state, state.ui_state.defs_by_name.find(state.lookup_key("distribution_window"))->second.definition);
			dist_windows.push_back(win1.get());
			add_child_to_front(std::move(win1));

			auto win2 = make_element_by_type<pop_distribution_window<dcon::religion_id>>(state, state.ui_state.defs_by_name.find(state.lookup_key("distribution_window"))->second.definition);
			dist_windows.push_back(win2.get());
			add_child_to_front(std::move(win2));

			auto win3 = make_element_by_type<pop_distribution_window<dcon::ideology_id>>(state, state.ui_state.defs_by_name.find(state.lookup_key("distribution_window"))->second.definition);
			dist_windows.push_back(win3.get());
			add_child_to_front(std::move(win3));

			auto win4 = make_element_by_type<pop_distribution_window<dcon::culture_id>>(state, state.ui_state.defs_by_name.find(state.lookup_key("distribution_window"))->second.definition);
			dist_windows.push_back(win4.get());
			add_child_to_front(std::move(win4));

			auto win5 = make_element_by_type<pop_distribution_window<dcon::issue_option_id>>(state, state.ui_state.defs_by_name.find(state.lookup_key("distribution_window"))->second.definition);
			dist_windows.push_back(win5.get());
			add_child_to_front(std::move(win5));

			auto win6 = make_element_by_type<pop_distribution_window<dcon::political_party_id>>(state, state.ui_state.defs_by_name.find(state.lookup_key("distribution_window"))->second.definition);
			dist_windows.push_back(win6.get());
			add_child_to_front(std::move(win6));

			// It should be proper to reposition the windows now
			const xy_pair cell_offset =
					state.ui_defs.gui[state.ui_state.defs_by_name.find(state.lookup_key("popdistribution_start"))->second.definition].position;
			const xy_pair cell_size =
					state.ui_defs.gui[state.ui_state.defs_by_name.find(state.lookup_key("popdistribution_offset"))->second.definition].position;
			xy_pair offset = cell_offset;
			for(auto const win : dist_windows) {
				win->base_data.position = offset;
				offset.x += cell_size.x;
				if(offset.x + cell_size.x >= base_data.size.x) {
					offset.x = cell_offset.x;
					offset.y += cell_size.y;
				}
			}
		}

		{
			// Now add the filtering windows
			const xy_pair cell_offset =
					state.ui_defs.gui[state.ui_state.defs_by_name.find(state.lookup_key("popfilter_start"))->second.definition].position;
			const xy_pair cell_size =
					state.ui_defs.gui[state.ui_state.defs_by_name.find(state.lookup_key("popfilter_offset"))->second.definition].position;
			xy_pair offset = cell_offset;

			// The icons go up a little, to leave room for the percentages between them and the charts
			auto const share_def = find_share_text_definition(state);
			auto const share_top = int16_t(cell_offset.y + 51);
			if(share_def)
				offset.y -= 8;

			state.world.for_each_pop_type([&](dcon::pop_type_id id) {
				auto win = make_element_by_type<pop_filter_button>(state,
						state.ui_state.defs_by_name.find(state.lookup_key("pop_filter_button"))->second.definition);
				Cyto::Any payload = id;
				win->base_data.position = offset;
				win->impl_set(state, payload);
				auto const icon_width = win->base_data.size.x;
				add_child_to_front(std::move(win));

				if(share_def) {
					auto txt = make_element_by_type<pop_type_share_text>(state, share_def);
					txt->type = id;
					txt->base_data.position.x = int16_t(offset.x + (icon_width - pop_type_share_text::text_width) / 2);
					txt->base_data.position.y = share_top;
					add_child_to_front(std::move(txt));
				}

				offset.x += cell_size.x;
				pop_filters.push_back(true);
			});
		}

		// Retain Zombie's native POP details and POP-budget screens. Like the
		// native demographics window, attach details to the root.
		auto win7 = alice_ui::make_pop_details_main(state);
		details_win = win7.get();
		details_win->set_visible(state, false);
		state.ui_state.root->add_child_to_back(std::move(win7));

		{
			auto ptr = make_element_by_type<national_focus_window>(state, "state_focus_window");
			ptr->set_visible(state, false);
			nf_win = ptr.get();
			add_child_to_front(std::move(ptr));
		}
	}

	std::unique_ptr<element_base> make_child(sys::state& state, std::string_view name, dcon::gui_def_id id) noexcept override {
		if(name == "main_bg") {
			return make_element_by_type<image_element_base>(state, id);
		} else if(name == "bg_pops") {
			return make_element_by_type<opaque_element_base>(state, id);
		} else if(name == "close_button") {
			return make_element_by_type<generic_close_button>(state, id);
		} else if(name == "pop_list") {
			auto ptr = make_element_by_type<pop_listbox>(state, id);
			country_pop_listbox = ptr.get();
			return ptr;
		} else if(name == "external_scroll_slider") {
			auto ptr = make_element_by_type<opaque_element_base>(state, id);
			return ptr;
		} else if(name == "sortby_size_button") {
			auto ptr = make_element_by_type<pop_sort_button<pop_list_sort::size>>(state, id);
			return ptr;
		} else if(name == "sortby_type_button") {
			auto ptr = make_element_by_type<pop_sort_button<pop_list_sort::type>>(state, id);
			return ptr;
		} else if(name == "sortby_nationality_button") {
			auto ptr = make_element_by_type<pop_sort_button<pop_list_sort::nationality>>(state, id);
			return ptr;
		} else if(name == "sortby_religion_button") {
			auto ptr = make_element_by_type<pop_sort_button<pop_list_sort::religion>>(state, id);
			return ptr;
		} else if(name == "sortby_location_button") {
			auto ptr = make_element_by_type<pop_sort_button<pop_list_sort::location>>(state, id);
			return ptr;
		} else if(name == "sortby_mil_button") {
			auto ptr = make_element_by_type<pop_sort_button<pop_list_sort::mil>>(state, id);
			ptr->set_button_text(state, ""); // Nudge clear
			ptr->base_data.position.y -= 1;	 // Nudge
			return ptr;
		} else if(name == "sortby_con_button") {
			auto ptr = make_element_by_type<pop_sort_button<pop_list_sort::con>>(state, id);
			ptr->set_button_text(state, ""); // Nudge clear
			ptr->base_data.position.y -= 1;	 // Nudge
			return ptr;
		} else if(name == "sortby_ideology_button") {
			auto ptr = make_element_by_type<pop_sort_button<pop_list_sort::ideology>>(state, id);
			ptr->set_button_text(state, ""); // Nudge clear
			ptr->base_data.position.y -= 1;	 // Nudge
			return ptr;
		} else if(name == "sortby_issues_button") {
			auto ptr = make_element_by_type<pop_sort_button<pop_list_sort::issues>>(state, id);
			ptr->set_button_text(state, ""); // Nudge clear
			ptr->base_data.position.y -= 1;	 // Nudge
			return ptr;
		} else if(name == "sortby_unemployment_button") {
			auto ptr = make_element_by_type<pop_sort_button<pop_list_sort::unemployment>>(state, id);
			ptr->set_button_text(state, ""); // Nudge clear
			ptr->base_data.position.y -= 1;	 // Nudge
			return ptr;
		} else if(name == "sortby_cash_button") {
			auto ptr = make_element_by_type<pop_sort_button<pop_list_sort::cash>>(state, id);
			ptr->set_button_text(state, ""); // Nudge clear
			ptr->base_data.position.y -= 1;	 // Nudge
			return ptr;
		} else if(name == "sortby_subsistence_button") {
			auto ptr = make_element_by_type<pop_sort_button<pop_list_sort::life_needs>>(state, id);
			ptr->set_button_text(state, ""); // Nudge clear
			ptr->base_data.position.y -= 1;	 // Nudge
			return ptr;
		} else if(name == "sortby_eve_button") {
			auto ptr = make_element_by_type<pop_sort_button<pop_list_sort::everyday_needs>>(state, id);
			ptr->set_button_text(state, ""); // Nudge clear
			ptr->base_data.position.y -= 1;	 // Nudge
			return ptr;
		} else if(name == "sortby_luxury_button") {
			auto ptr = make_element_by_type<pop_sort_button<pop_list_sort::luxury_needs>>(state, id);
			ptr->set_button_text(state, ""); // Nudge clear
			ptr->base_data.position.y -= 1;	 // Nudge
			return ptr;
		} else if(name == "sortby_revoltrisk_button") {
			auto ptr = make_element_by_type<pop_sort_button<pop_list_sort::revoltrisk>>(state, id);
			ptr->set_button_text(state, ""); // Nudge clear
			ptr->base_data.position.y -= 1;	 // Nudge
			return ptr;
		} else if(name == "sortby_change_button") {
			auto ptr = make_element_by_type<pop_sort_button<pop_list_sort::change>>(state, id);
			ptr->set_button_text(state, ""); // Nudge clear
			ptr->base_data.position.y -= 1;	 // Nudge
			return ptr;
		} else if(name == "sortby_literacy_button") {
			auto ptr = make_element_by_type<pop_sort_button<pop_list_sort::literacy>>(state, id);
			ptr->set_button_text(state, ""); // Nudge clear
			ptr->base_data.position.y -= 1;	 // Nudge
			return ptr;
		} else if(name == "pop_province_list") {
			auto ptr = make_element_by_type<pop_left_side_listbox>(state, id);
			left_side_listbox = ptr.get();
			return ptr;
		} else if(name == "popfilter_all") {
			return make_element_by_type<pop_filter_select_button<true>>(state, id);
		} else if(name == "popfilter_deselect_all") {
			return make_element_by_type<pop_filter_select_button<false>>(state, id);
		} else {
			return nullptr;
		}
	}

	void on_update(sys::state& state) noexcept override {
		if(country_pop_listbox) {
			update_pop_list(state);
			sort_pop_list(state);
			country_pop_listbox->update(state);
		}
		if(left_side_listbox) {
			left_side_listbox->row_contents.clear();
			populate_left_side_list(state);
			left_side_listbox->update(state);
		}
		window_element_base::on_update(state);
	}

	message_result set(sys::state& state, Cyto::Any& payload) noexcept override {
		if(payload.holds_type<pop_list_filter>()) {
			filter = any_cast<pop_list_filter>(payload);
			impl_on_update(state);
			return message_result::consumed;
		} else if(payload.holds_type<pop_details_data>()) {
			auto data = any_cast<pop_details_data>(payload);
			if(details_win && std::holds_alternative<dcon::pop_id>(data)) {
				auto pop_ptr = static_cast<dcon::pop_id*>(details_win->get_by_name(state, "for_pop"));
				if(pop_ptr) {
					*pop_ptr = std::get<dcon::pop_id>(data);
					if(!details_win->is_visible())
						details_win->set_visible(state, true);
					else
						details_win->impl_on_update(state);
					if(details_win->parent)
						details_win->parent->move_child_to_front(details_win);
				}
			}
			return message_result::consumed;
		} else if(payload.holds_type<pop_left_side_expand_action>()) {
			auto expand_action = any_cast<pop_left_side_expand_action>(payload);
			auto sid = std::get<dcon::state_instance_id>(expand_action);
			view_expanded_state[dcon::state_instance_id::value_base_t(sid.index())] =
					!view_expanded_state[dcon::state_instance_id::value_base_t(sid.index())];
			impl_on_update(state);
			return message_result::consumed;
		} else if(payload.holds_type<pop_filter_data>()) {
			auto data = any_cast<pop_filter_data>(payload);
			auto ptid = std::get<dcon::pop_type_id>(data);
			pop_filters[dcon::pop_type_id::value_base_t(ptid.index())] = !pop_filters[dcon::pop_type_id::value_base_t(ptid.index())];
			impl_on_update(state);
			return message_result::consumed;
		} else if(payload.holds_type<pop_filter_select_action>()) {
			auto data = any_cast<pop_filter_select_action>(payload);
			state.world.for_each_pop_type(
					[&](dcon::pop_type_id id) { pop_filters[dcon::pop_type_id::value_base_t(id.index())] = data.value; });
			impl_on_update(state);
			return message_result::consumed;
		} else if(payload.holds_type<pop_list_sort>()) {
			auto new_sort = any_cast<pop_list_sort>(payload);
			sort_ascend = (new_sort == sort) ? !sort_ascend : true;
			sort = new_sort;
			impl_on_update(state);
			return message_result::consumed;
		}
		return message_result::unseen;
	}

	message_result get(sys::state& state, Cyto::Any& payload) noexcept override {
		if(payload.holds_type<pop_list_filter>()) {
			payload.emplace<pop_list_filter>(filter);
			return message_result::consumed;
		} else if(payload.holds_type<pop_left_side_expand_action>()) {
			auto expand_action = any_cast<pop_left_side_expand_action>(payload);
			auto sid = std::get<dcon::state_instance_id>(expand_action);
			payload.emplace<pop_left_side_expand_action>(
					pop_left_side_expand_action(view_expanded_state[dcon::state_instance_id::value_base_t(sid.index())]));
			return message_result::consumed;
		} else if(payload.holds_type<pop_filter_data>()) {
			auto data = any_cast<pop_filter_data>(payload);
			auto ptid = std::get<dcon::pop_type_id>(data);
			payload.emplace<pop_filter_data>(pop_filter_data(bool(pop_filters[dcon::pop_type_id::value_base_t(ptid.index())])));
			return message_result::consumed;
		} else if(payload.holds_type<dcon::state_instance_id>()) {
			payload.emplace<dcon::state_instance_id>(focus_state);
			return message_result::consumed;
		}
		return message_result::unseen;
	}

	friend class pop_national_focus_button;
	friend std::vector<dcon::pop_id> const& get_pop_window_list(sys::state& state);
	friend dcon::pop_id get_pop_details_pop(sys::state& state);
};

} // namespace ui
