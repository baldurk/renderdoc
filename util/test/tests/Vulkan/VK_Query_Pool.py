import rdtest


class VK_Query_Pool(rdtest.TestCase):
    demos_test_name = "VK_Query_Pool"

    def check_capture(self):
        last_action = self.get_last_action()

        self.set_event(last_action.eventId, True)

        for event_name in [
            "Query Copy Prev",
            "Query Reset Prev",
            "Query Cur Begin",
            "Query Cur End",
        ]:
            event = self.find_action(event_name)
            assert event is not None
            self.set_event(event.eventId + 1, True)

        self.check_triangle(out=last_action.copyDestination)
