#!/usr/bin/env python3

import glob
import os
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MODES = ("happy", "validation", "capacity", "dispatch")

HARNESS = r'''
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "Context.h"
#include "Error.h"
#include "Top.h"

static int failures;

static void expect_error(const char *name, Error__ERROR got, Error__ERROR want) {
    if (got != want) {
        fprintf(stderr, "FAIL %s: got %d, want %d\n", name, (int)got, (int)want);
        failures++;
    }
}

static void happy_scenario(void) {
    Error__ERROR ee = Error__OK;
    int32_t oid = 0;

    Top__discard_order(&ee);
    expect_error("discard without draft", ee, Error__NoDraftInProgress);

    Top__create_order(Context__default_addr + 1, 1, &ee);
    expect_error("create order", ee, Error__OK);
    Top__add_product_order(1, 2, &ee);
    expect_error("add product", ee, Error__OK);
    Top__place_order(&ee, &oid);
    expect_error("place order", ee, Error__OK);
    if (oid != 1) {
        fprintf(stderr, "FAIL placed order id: got %d, want 1\n", (int)oid);
        failures++;
    }

    Top__kitchen_take_next_order(&ee);
    expect_error("take to kitchen", ee, Error__OK);
    Top__kitchen_ready_order(oid, &ee);
    expect_error("mark ready", ee, Error__OK);
    Top__dispatch_step(&ee);
    expect_error("dispatch", ee, Error__OK);
    Top__send_driver(1, &ee);
    expect_error("send driver", ee, Error__OK);
    Top__driver_deliver_next(1, &ee, &oid);
    expect_error("deliver next", ee, Error__OK);
    Top__driver_return(1, &ee);
    expect_error("return driver", ee, Error__OK);
}

static void validation_scenario(void) {
    Error__ERROR ee = Error__OK;

    Top__create_order(Context__default_addr, 1, &ee);
    expect_error("reject default address", ee, Error__InvalidAddress);
    Top__create_order(1, Context__default_user, &ee);
    expect_error("reject default user", ee, Error__InvalidUser);
    Top__create_order(1, 1, &ee);
    expect_error("create draft", ee, Error__OK);

    Top__add_product_order(Context__default_prod, 1, &ee);
    expect_error("reject default product", ee, Error__InvalidProduct);
    Top__add_product_order(1, 0, &ee);
    expect_error("reject zero quantity", ee, Error__InvalidProduct);
    Top__add_product_order(1, 21, &ee);
    expect_error("reject overflow", ee, Error__QuantityOverflow);
    Top__discard_order(&ee);
    expect_error("discard draft", ee, Error__OK);
    Top__discard_order(&ee);
    expect_error("discard twice", ee, Error__NoDraftInProgress);
}

static void capacity_scenario(void) {
    Error__ERROR ee = Error__OK;
    int32_t oid = 0;

    for (int i = 0; i < 30; i++) {
        Top__create_order(1, 1, &ee);
        expect_error("capacity draft", ee, Error__OK);
        Top__add_product_order(1, 1, &ee);
        expect_error("capacity product", ee, Error__OK);
        Top__place_order(&ee, &oid);
        expect_error("capacity place", ee, Error__OK);
    }

    Top__create_order(1, 1, &ee);
    expect_error("filled queue", ee, Error__QueueIsFull);

    for (int i = 0; i < 5; i++) {
        Top__kitchen_take_next_order(&ee);
        expect_error("fill kitchen", ee, Error__OK);
    }
    Top__kitchen_take_next_order(&ee);
    expect_error("filled kitchen", ee, Error__KitchenIsFull);
}

static void dispatch_scenario(void) {
    Error__ERROR ee = Error__OK;
    int32_t oid = 0;

    Top__dispatch_step(&ee);
    expect_error("empty counter", ee, Error__CounterIsEmpty);

    for (int i = 0; i < 2; i++) {
        Top__create_order(1, 1, &ee);
        expect_error("draft for dispatch", ee, Error__OK);
        Top__add_product_order((i == 0) ? 1 : 2, 3, &ee);
        expect_error("product for dispatch", ee, Error__OK);
        Top__place_order(&ee, &oid);
        expect_error("place for dispatch", ee, Error__OK);
        Top__kitchen_take_next_order(&ee);
        expect_error("take for dispatch", ee, Error__OK);
        Top__kitchen_ready_order(oid, &ee);
        expect_error("ready for dispatch", ee, Error__OK);
    }

    Top__dispatch_step(&ee);
    expect_error("first assignment", ee, Error__OK);
    Top__dispatch_step(&ee);
    expect_error("second assignment", ee, Error__OK);

    Top__send_driver(1, &ee);
    expect_error("dispatch send", ee, Error__OK);
    Top__send_driver(1, &ee);
    expect_error("busy driver", ee, Error__DriverIsBusy);
}

int main(int argc, char **argv) {
    const char *mode = (argc > 1) ? argv[1] : "happy";
    if (strcmp(mode, "all") == 0) {
        const char *modes[] = {"happy", "validation", "capacity", "dispatch"};
        for (int i = 0; i < 4; i++) {
            Context__INITIALISATION();
            Error__INITIALISATION();
            Top__INITIALISATION();
            failures = 0;
            if (strcmp(modes[i], "happy") == 0) happy_scenario();
            else if (strcmp(modes[i], "validation") == 0) validation_scenario();
            else if (strcmp(modes[i], "capacity") == 0) capacity_scenario();
            else dispatch_scenario();
            if (failures) {
                fprintf(stderr, "%d assertion(s) failed in %s scenario\n",
                        failures, modes[i]);
                return 1;
            }
            printf("PASS: %s scenario\n", modes[i]);
        }
        return 0;
    }

    Context__INITIALISATION();
    Error__INITIALISATION();
    Top__INITIALISATION();

    if (strcmp(mode, "happy") == 0) happy_scenario();
    else if (strcmp(mode, "validation") == 0) validation_scenario();
    else if (strcmp(mode, "capacity") == 0) capacity_scenario();
    else if (strcmp(mode, "dispatch") == 0) dispatch_scenario();
    else {
        fprintf(stderr, "Unknown scenario: %s\n", mode);
        return 2;
    }

    if (failures) {
        fprintf(stderr, "%d scenario assertion(s) failed\n", failures);
        return 1;
    }
    printf("PASS: %s scenario\n", mode);
    return 0;
}
'''


def fail(message):
    print("Error:", message, file=sys.stderr)
    return 2


def main():
    mode = sys.argv[1] if len(sys.argv) > 1 else "all"
    if mode not in MODES + ("all",):
        print("Usage: run-scenarios.sh [happy|validation|capacity|dispatch|all]",
              file=sys.stderr)
        return 2

    lang_dir = os.path.join(ROOT, "lang", "c")
    if not os.path.isdir(lang_dir):
        lang_dir = os.path.join(ROOT, "lang")
    if not os.path.isdir(lang_dir) or not os.path.isfile(os.path.join(lang_dir, "Top.h")):
        return fail(
            "generated C sources are missing. Run the Atelier B generation step "
            "before testing."
        )

    with tempfile.TemporaryDirectory(prefix="mf-youfood-test-") as temp_dir:
        source = os.path.join(temp_dir, "scenario_harness.c")
        binary = os.path.join(temp_dir, "scenario_harness")
        with open(source, "w", encoding="utf-8") as handle:
            handle.write(HARNESS)

        generated = glob.glob(os.path.join(lang_dir, "*.c"))
        if not generated:
            return fail("lang/c contains no generated C implementation files")

        command = [
            "gcc",
            "-std=c11",
            "-I" + lang_dir,
            "-I" + os.path.join(ROOT, "ui"),
            source,
        ] + generated + ["-o", binary]
        build = subprocess.run(command, cwd=ROOT)
        if build.returncode != 0:
            return build.returncode

        run = subprocess.run([binary, mode], cwd=ROOT)
        return run.returncode


if __name__ == "__main__":
    sys.exit(main())
