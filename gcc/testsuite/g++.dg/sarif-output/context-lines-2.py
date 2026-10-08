from sarif import *

import pytest

@pytest.fixture(scope='function', autouse=True)
def sarif():
    return sarif_from_env()

def context_kinds(result):
    """Return the kind of each context line of RESULT."""
    return [location['properties']['gcc/context']
            for location in result.get('relatedLocations', [])
            if 'gcc/context' in location.get('properties', {})]

def test_instantiation_context_one_time(sarif):
    results = sarif['runs'][0]['results']
    assert len(results) == 2
    for result in results:
        assert result['level'] == 'error'
        assert 'cannot convert' in result['message']['text']

    # The first error holds the instantiation context, and the second error
    # in the same instantiation holds none, as in the text output.
    assert context_kinds(results[0]) == ['instantiation', 'instantiation-step']
    assert context_kinds(results[1]) == []
