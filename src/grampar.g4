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

	RULE_NAME ':'? production ('...' | ';');

production: pattern ('|' pattern)*;

pattern: symbol+;

symbol:

	NAME
|	RULE_NAME
|	LITERAL
|	WILDCARD
|	subpattern
|	optional
|	multiple
|	any
;

subpattern: '(' production ')';
optional:   '<' production '>';
multiple:   '[' production ']';
any:        '{' production '}';
