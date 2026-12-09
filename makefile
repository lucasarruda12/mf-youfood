build:
	gcc -I./lang/c -I./ui ./lang/c/* ./ui/*  -o youfood -lncurses

test-scenarios:
	python3 scripts/run-scenarios.py all

test-happy:
	python3 scripts/run-scenarios.py happy

test-validation:
	python3 scripts/run-scenarios.py validation

test-capacity:
	python3 scripts/run-scenarios.py capacity

test-dispatch:
	python3 scripts/run-scenarios.py dispatch
