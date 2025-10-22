grammar grampar;

options
{
	language = Cpp;
}

NUMBER: [0-9]+ ;

NAME: [A-Z][_A-Z0-9]* ;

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

start: rules*;

rules:

	RULE_NAME ':'? '|'? pipe ('...' | ';');

pipe: production ('|' production)*;

production: pattern+;

pattern:

	NAME
|	RULE_NAME
|	LITERAL
|	WILDCARD
|	subpattern
|	optional
|	multiple
|	any
;

subpattern: '(' pipe ')';
optional:   '<' pipe '>';
multiple:   '[' pipe ']';
any:        '{' pipe '}';
