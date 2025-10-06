grammar grampar;

options
{
	language = Cpp;
}

NAME: [A-Z][_A-Z0-9]*;

RULE_NAME: [a-z][-_a-z0-9]*;

fragment Q: '\'';
fragment NQ: ~['];
fragment BS: '\\';
fragment NL: '\n';
fragment OBC: '/*';
fragment CBC: '*/';

LITERAL: 'L'?  Q (BS  Q |  NQ)*  Q;

WILDCARD: '.';

IGNORE: . -> skip;

COMMENT:
(
		('//' .*? NL)
	|	(OBC .*  CBC)
)
-> skip;

start: ruledef*;

ruledef:

	RULE_NAME ':'? production ('|' production)* ('...' | ';');

set: pattern+ ('|' pattern+)* ('...' | ';');

production: pattern+;

pattern:

	NAME
|	RULE_NAME
|	LITERAL
|	WILDCARD
|	sequence
|	optional
|	multiple
|	any
;

sequence: '(' ( pattern+ ('|' pattern+)* ) ')';
optional: '<' ( pattern+ ('|' pattern+)* ) '>';
multiple: '[' ( pattern+ ('|' pattern+)* ) ']';
any:      '{' ( pattern+ ('|' pattern+)* ) '}';
