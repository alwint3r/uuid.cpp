#!/bin/bash

set -e

BINARY="build/uuid_example"

if [ ! -x "${BINARY}" ]; then
	echo "Build the project first by running ./build.sh"
	exit 1
fi

"${BINARY}" "$@"
