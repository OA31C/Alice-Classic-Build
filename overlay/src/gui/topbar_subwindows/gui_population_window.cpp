#include "gui_population_window.hpp"
#include "demographics.hpp"
#include "gui_modifier_tooltips.hpp"
#include "gui_trigger_tooltips.hpp"
#include "triggers.hpp"

namespace ui {

std::vector<dcon::pop_id> const& get_pop_window_list(sys::state& state) {
	static const std::vector<dcon::pop_id> empty{};
	if(state.ui_state.population_subwindow) {
		auto const window = static_cast<population_window*>(state.ui_state.population_subwindow);
		if(window->country_pop_listbox)
			return window->country_pop_listbox->row_contents;
	}
	return empty;
}

dcon::pop_id get_pop_details_pop(sys::state& state) {
	dcon::pop_id id{};
	if(state.ui_state.population_subwindow) {
		auto win = static_cast<population_window*>(state.ui_state.population_subwindow)->details_win;
		if(win) {
			auto pop_ptr = static_cast<dcon::pop_id*>(win->get_by_name(state, "for_pop"));
			if(pop_ptr)
				id = *pop_ptr;
		}
	}
	return id;
}

void pop_national_focus_button::button_action(sys::state& state) noexcept {
	if(parent) {
		Cyto::Any payload = dcon::state_instance_id{};
		parent->impl_get(state, payload);

		auto pop_window = static_cast<population_window*>(state.ui_state.population_subwindow);
		pop_window->focus_state = any_cast<dcon::state_instance_id>(payload);
		pop_window->nf_win->set_visible(state, !pop_window->nf_win->is_visible());
		pop_window->nf_win->base_data.position = base_data.position;
		pop_window->move_child_to_front(pop_window->nf_win);
		pop_window->impl_on_update(state);
	}
}

} // namespace ui
